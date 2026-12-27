"""`homm1 ripple`: status per edge kind, merges with and without conflicts, and
the export's refusals, commits and push.

Everything runs on temporary repositories with a local bare repository as
`origin`; no network and no compiler. The export's generator and every edge
check are stubs passed in; the publishing step is the real one.
"""
from __future__ import annotations

import json
from pathlib import Path
import re
import subprocess
import tempfile
import unittest

from homm1 import branch_section, ripple
from homm1.clean.publish import publish
from homm1.clean.run import PROVENANCE

CONFIG = """
remote = "origin"

[branch.decomp]
ref = "decomp-buka-2003"
[branch.source]
ref = "source-buka-2003"
[branch.engine]
ref = "engine-buka-2003"
about = "Hand-edited engine"
[branch.new-world]
ref = "new-world"
[branch.te]
ref = "engine-te"
[branch.new-world-te]
ref = "new-world-te"
[branch.win95]
ref = "decomp-win95-1.0"
[branch.win95-source]
ref = "source-win95-1.0"
[branch.classic]
ref = "classic-buka-2003"
[branch.later]
planned = true

[[edge]]
from = "decomp"
to = "source"
kind = "export"
[[edge.check]]
name = "build"
run = ["true"]

[[edge]]
from = "source"
to = "engine"
kind = "merge"
own = ["README.md"]
[[edge.check]]
name = "engine build"
run = ["true"]

[[edge]]
from = "engine"
to = "new-world"
kind = "merge"
[[edge.check]]
name = "tests"
run = ["true"]

[[edge]]
from = "engine"
to = "te"
kind = "merge"

[[edge]]
from = "te"
to = "new-world-te"
kind = "none"

[[edge]]
from = "new-world"
to = "new-world-te"
kind = "merge"

[[edge]]
from = "decomp"
to = "win95"
kind = "none"

[[edge]]
from = "win95"
to = "win95-source"
kind = "none"
note = "generated on request"

[[edge]]
from = "decomp"
to = "classic"
kind = "export"
variant = "classic"

[[edge]]
from = "engine"
to = "later"
kind = "merge"
"""


def git(cwd, *argv, input=None):
    return subprocess.run(("git", *argv), cwd=cwd, check=True, text=True, input=input,
                          capture_output=True).stdout.strip()


class Lines(list):
    """A Log sink; keeps the messages without the `[ripple] ` prefix."""

    def __call__(self, line):
        self.append(line.removeprefix("[ripple] "))

    def text(self):
        return "\n".join(self)


def passed(check, tree, log):
    return ripple.CheckResult(check, "passed")


def failed(check, tree, log):
    return ripple.CheckResult(check, "failed", "exited 1")


class Repo(unittest.TestCase):
    """A work repository on decomp with a bare `origin`."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        base = Path(self.tmp.name)
        self.origin = base / "origin.git"
        git(base, "init", "-q", "--bare", str(self.origin))
        self.root = base / "work"
        self.root.mkdir()
        git(self.root, "init", "-q", "-b", "decomp-buka-2003")
        git(self.root, "config", "user.name", "Test")
        git(self.root, "config", "user.email", "test@example.invalid")
        git(self.root, "remote", "add", "origin", str(self.origin))
        self.graph = ripple.load(CONFIG)
        self.git = ripple.Git(self.root)
        self.base = self.commit("start", {".gitignore": "build/\n", "src/a.cpp": "a1\n"})

    def tearDown(self):
        self.tmp.cleanup()

    def log(self):
        log = ripple.Log(Lines())
        self.addCleanup(log.close)
        return log

    def commit(self, message, files, cwd=None):
        cwd = cwd or self.root
        for name, text in files.items():
            path = Path(cwd) / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text)
        git(cwd, "add", "-A")
        git(cwd, "commit", "-q", "-m", message)
        return git(cwd, "rev-parse", "HEAD")

    def push(self, *refs):
        git(self.root, "push", "-q", "origin", *refs)

    def export(self, decomp, text="int x;\n", branch="source-buka-2003"):
        """What `homm1 clean --publish` commits for `decomp`."""
        return publish(self.root, {"a.cpp": text.encode()}, decomp, branch)

    def edges(self):
        tips, edges = ripple.collect(self.git, self.graph)
        return {(e.edge.up.key, e.edge.down.key): e for e in edges}, tips


class StatusTests(Repo):
    def test_export_level_and_behind(self):
        self.export(self.base)
        edges, _ = self.edges()
        self.assertEqual(edges["decomp", "source"].state, "level")
        self.commit("more", {"src/a.cpp": "a2\n"})
        self.commit("more again", {"src/a.cpp": "a3\n"})
        edges, _ = self.edges()
        self.assertEqual(edges["decomp", "source"].state, "behind")
        self.assertEqual(edges["decomp", "source"].data["behind"], 2)
        self.assertIn("has 2 commit(s) since", edges["decomp", "source"].summary)

    def test_merge_level_behind_and_unrelated(self):
        first = self.export(self.base)
        git(self.root, "branch", "engine-buka-2003", first)
        edges, _ = self.edges()
        self.assertEqual(edges["source", "engine"].state, "level")
        self.export(self.commit("more", {"src/a.cpp": "a2\n"}), "int y;\n")
        edges, _ = self.edges()
        engine = edges["source", "engine"]
        self.assertEqual((engine.state, engine.data["missing"]), ("behind", 1))
        git(self.root, "update-ref", "refs/heads/engine-buka-2003", self.base)
        edges, _ = self.edges()
        self.assertTrue(edges["source", "engine"].data["unrelated"])
        self.assertIn("shares no history", edges["source", "engine"].summary)

    def test_planned_and_none_edges_do_not_count(self):
        git(self.root, "branch", "decomp-win95-1.0")
        self.commit("more", {"src/a.cpp": "a2\n"})
        edges, _ = self.edges()
        self.assertEqual(edges["engine", "later"].state, "planned")
        self.assertEqual(edges["decomp", "win95"].state, "reported")
        self.assertEqual(edges["decomp", "win95"].data["upstream_since"], 1)

    def test_a_reported_generated_branch_shows_the_commit_it_records(self):
        self.export(self.base, branch="source-win95-1.0")
        self.commit("more", {"src/a.cpp": "a2\n"})
        git(self.root, "branch", "decomp-win95-1.0")
        edges, _ = self.edges()
        source = edges["win95", "win95-source"]
        self.assertEqual((source.state, source.data["behind"]), ("reported", 1))
        self.assertIn(f"records win95 {self.base[:9]}", source.summary)
        self.assertEqual(source.detail, ["generated on request"])

    def test_local_ahead_and_behind_origin(self):
        self.export(self.base)
        self.export(self.base, branch="classic-buka-2003")
        for branch, start in (("engine-buka-2003", "source-buka-2003"),
                              ("new-world", "engine-buka-2003"), ("engine-te", "engine-buka-2003"),
                              ("new-world-te", "new-world")):
            git(self.root, "branch", branch, start)
        self.push("--all")
        out = Lines()
        self.assertEqual(ripple.status(self.git, self.graph, fetch_first=True, as_json=False,
                                       out=out), 0, out.text())
        self.assertIn("engine -> new-world", out.text())
        self.commit("lane work", {"src/a.cpp": "a2\n"})              # decomp ahead
        _, tips = self.edges()
        decomp = next(t for t in tips if t.branch.key == "decomp")
        self.assertEqual(decomp.relation(), "local 1 ahead of origin (not pushed)")
        self.assertTrue(decomp.unpushed)
        self.push("decomp-buka-2003")
        git(self.root, "fetch", "-q", "origin")
        git(self.root, "reset", "-q", "--hard", self.base)           # decomp behind
        _, tips = self.edges()
        decomp = next(t for t in tips if t.branch.key == "decomp")
        self.assertEqual(decomp.relation(), "local 1 behind origin")
        self.assertFalse(decomp.unpushed)
        self.assertEqual(decomp.commit, git(self.root, "rev-parse", "origin/decomp-buka-2003"))

    def test_status_json(self):
        self.export(self.base)
        out = Lines()
        rc = ripple.status(self.git, self.graph, fetch_first=False, as_json=True, out=out)
        self.assertEqual(rc, 1)
        data = json.loads(out.text())
        engine = next(b for b in data["branches"] if b["key"] == "engine")
        self.assertEqual(engine["about"], "Hand-edited engine")
        source = next(e for e in data["edges"] if e["to"] == "source")
        self.assertEqual((source["state"], source["records"]), ("level", self.base))


class MergeTests(Repo):
    def setUp(self):
        super().setUp()
        self.first = self.export(self.base)
        git(self.root, "checkout", "-q", "-b", "engine-buka-2003", self.first)
        self.engine = self.commit("Name the engine's sides", {"engine.h": "enum Side {};\n"})
        git(self.root, "checkout", "-q", "-b", "new-world")
        self.commit("Add a portable window", {"window.cpp": "int w;\n"})
        git(self.root, "checkout", "-q", "-b", "new-world-te")
        git(self.root, "branch", "engine-te", "engine-buka-2003")
        git(self.root, "checkout", "-q", "decomp-buka-2003")
        self.push("--all")
        git(self.root, "fetch", "-q", "origin")

    def merge(self, branch, *, push=False, runner=passed, log=None):
        return ripple.merge(self.root, self.graph, branch, push=push, fetch_first=False,
                            log=log or self.log(), runner=runner)

    def test_an_export_reaches_new_world_through_the_hand_edited_engine(self):
        decomp = self.commit("more", {"src/a.cpp": "a2\n"})
        second = self.export(decomp, "int y;\n")
        self.push("decomp-buka-2003", "source-buka-2003")
        seen = []

        def check(check, tree, log):
            seen.append(check.name)
            self.assertEqual((tree / "a.cpp").read_text(), "int y;\n")
            self.assertEqual((tree / "engine.h").read_text(), "enum Side {};\n")
            return ripple.CheckResult(check, "passed")

        log = self.log()
        self.assertEqual(self.merge("engine", push=True, runner=check, log=log), 0, log.out.text())
        engine = git(self.origin, "rev-parse", "engine-buka-2003")
        self.assertTrue(self.git.is_ancestor(second, engine))
        self.assertTrue(self.git.is_ancestor(self.engine, engine))
        self.assertIn(f"The export of decomp {decomp[:9]}.",
                      git(self.root, "log", "-1", "--format=%B", engine))
        edges, _ = self.edges()
        self.assertEqual(edges["source", "engine"].state, "level")
        self.assertEqual(edges["engine", "new-world"].state, "behind")

        log = self.log()
        self.assertEqual(self.merge("new-world", push=True, runner=check, log=log), 0,
                         log.out.text())
        new_world = git(self.origin, "rev-parse", "new-world")
        self.assertTrue(self.git.is_ancestor(engine, new_world))
        self.assertEqual(git(self.origin, "show", "new-world:window.cpp"), "int w;")
        self.assertEqual(git(self.origin, "ls-tree", "--name-only", second), "a.cpp")
        self.assertEqual(seen, ["engine build", "tests"])
        for branch in ("engine", "new-world"):
            self.assertFalse((self.root / f"build/ripple/merge-{branch}").exists())

    def test_a_branch_with_two_edges_takes_the_merge(self):
        self.assertEqual(self.graph.edge_into("new-world-te", "merge").up.key, "new-world")
        git(self.root, "checkout", "-q", "new-world")
        tip = self.commit("Add sound", {"sound.cpp": "int s;\n"})
        git(self.root, "checkout", "-q", "decomp-buka-2003")
        self.assertEqual(self.merge("new-world-te"), 0)
        self.assertTrue(self.git.is_ancestor(tip, "new-world-te"))

    def test_push_waits_for_the_upstream_push(self):
        self.export(self.commit("more", {"src/a.cpp": "a2\n"}), "int y;\n")
        with self.assertRaisesRegex(ripple.RippleError, "push source-buka-2003 first"):
            self.merge("engine", push=True)
        self.push("decomp-buka-2003", "source-buka-2003")
        self.merge("engine")
        with self.assertRaisesRegex(ripple.RippleError, "push engine-buka-2003 first"):
            self.merge("new-world", push=True)

    def test_conflict_leaves_the_worktree(self):
        git(self.root, "checkout", "-q", "engine-buka-2003")
        self.commit("A manual engine edit", {"a.cpp": "int engine;\n"})
        git(self.root, "checkout", "-q", "decomp-buka-2003")
        self.export(self.commit("more", {"src/a.cpp": "a2\n"}), "int y;\n")
        log = self.log()
        self.assertEqual(self.merge("engine", log=log), 1)
        self.assertIn("conflicts in 1 file(s)", log.out.text())
        self.assertIn("  a.cpp", log.out)
        tree = self.root / "build/ripple/merge-engine"
        self.assertTrue((tree / "a.cpp").read_text().startswith("<<<<<<<"))
        with self.assertRaisesRegex(ripple.RippleError, "in the middle of a merge"):
            self.merge("engine")
        # Resolved and committed there, the same command goes on to the checks.
        self.commit("Merge the export", {"a.cpp": "int engine_y;\n"}, cwd=tree)
        self.assertEqual(self.merge("engine"), 0)
        self.assertFalse(tree.exists())

    def readmes(self, source, engine):
        """A README on both branches: `source` changes it after engine made it its own."""
        lines = "".join(f"{number}\n" for number in range(20))
        git(self.root, "checkout", "-q", "source-buka-2003")
        self.commit("A README", {"README.md": lines})
        git(self.root, "checkout", "-q", "engine-buka-2003")
        git(self.root, "merge", "-q", "--no-edit", "source-buka-2003")
        self.commit("A manual engine README", {"README.md": engine(lines)})
        git(self.root, "checkout", "-q", "source-buka-2003")
        self.commit("Another README and code", {"README.md": source(lines), "new.cpp": "new\n"})
        git(self.root, "checkout", "-q", "decomp-buka-2003")
        log = self.log()
        self.assertEqual(self.merge("engine", log=log), 0, log.out.text())
        self.assertEqual(git(self.root, "show", "engine-buka-2003:README.md") + "\n",
                         engine(lines))
        self.assertEqual(git(self.root, "show", "engine-buka-2003:new.cpp"), "new")
        self.assertIn("engine-buka-2003 keeps its own README.md", log.out.text())
        parents = git(self.root, "rev-list", "--parents", "-1", "engine-buka-2003").split()
        self.assertEqual(len(parents), 3)
        self.assertNotIn("Conflicts", git(self.root, "log", "-1", "--format=%B",
                                          "engine-buka-2003"))

    def test_a_merge_keeps_the_readme_that_git_would_combine(self):
        self.readmes(lambda lines: lines + "source section\n",
                     lambda lines: "engine section\n" + lines)

    def test_a_merge_keeps_the_readme_that_conflicts(self):
        self.readmes(lambda lines: lines.replace("5\n", "source\n"),
                     lambda lines: lines.replace("5\n", "engine\n"))

    def test_an_unchanged_own_file_is_not_mentioned(self):
        self.export(self.commit("more", {"src/a.cpp": "a2\n"}), "int y;\n")
        log = self.log()
        self.assertEqual(self.merge("engine", log=log), 0)
        self.assertNotIn("keeps its own", log.out.text())

    def test_failed_check_keeps_the_merge_local(self):
        self.export(self.commit("more", {"src/a.cpp": "a2\n"}), "int y;\n")
        before = git(self.origin, "rev-parse", "engine-buka-2003")
        self.assertEqual(self.merge("engine", runner=failed), 1)
        self.assertTrue((self.root / "build/ripple/merge-engine").is_dir())
        self.assertEqual(git(self.origin, "rev-parse", "engine-buka-2003"), before)

    def test_a_branch_checked_out_elsewhere_is_refused(self):
        git(self.root, "worktree", "add", "-q", str(Path(self.tmp.name) / "mine"),
            "engine-buka-2003")
        with self.assertRaisesRegex(ripple.RippleError, "is checked out at"):
            self.merge("engine")


class CheckTests(Repo):
    def test_a_check_reports_its_exit_code_and_drops_the_build_shell(self):
        import os
        from unittest import mock
        script = 'test -z "$HOMM1_DIR" && test -z "$PYTHONPATH" && exit 3'
        with mock.patch.dict(os.environ, {"HOMM1_DIR": "/elsewhere", "PYTHONPATH": "/elsewhere"}):
            result = ripple.run_check(ripple.Check("env", ("sh", "-c", script)), self.root,
                                      self.log())
        self.assertEqual((result.state, result.detail), ("failed", "exited 3"))


class ExportTests(Repo):
    def setUp(self):
        super().setUp()
        self.generated = []

    def generate(self, root, out, edge, log):
        self.generated.append((edge.down.ref, edge.variant))
        out.mkdir(parents=True)
        publish(root, {"src/a.cpp": git(root, "show", "HEAD:src/a.cpp").encode()},
                git(root, "rev-parse", "HEAD"), edge.down.ref)

    def run_export(self, push, runner=passed, branch="source"):
        return ripple.export(self.root, self.graph, branch, push=push, fetch_first=False,
                             log=self.log(), generate=self.generate, runner=runner)

    def test_each_generated_branch_takes_its_own_variant(self):
        self.assertEqual(self.run_export(push=False), 0)
        self.assertEqual(self.run_export(push=False, branch="classic"), 0)
        self.assertEqual(self.generated, [("source-buka-2003", "source"),
                                          ("classic-buka-2003", "classic")])
        with self.assertRaisesRegex(ripple.RippleError, "takes no export"):
            self.run_export(push=False, branch="engine")

    def test_refuses_a_dirty_checkout_and_another_branch(self):
        (self.root / "notes.txt").write_text("x\n")
        with self.assertRaisesRegex(ripple.RippleError, "dirty checkout"):
            self.run_export(push=False)
        (self.root / "notes.txt").unlink()
        git(self.root, "checkout", "-q", "-b", "lane/x")
        with self.assertRaisesRegex(ripple.RippleError, "on lane/x"):
            self.run_export(push=False)
        self.assertEqual(self.generated, [])

    def test_exports_checks_and_pushes_a_fast_forward(self):
        self.push("decomp-buka-2003")
        self.assertEqual(self.run_export(push=True), 0)
        source = self.git.commit("refs/heads/source-buka-2003")
        self.assertEqual(git(self.origin, "rev-parse", "source-buka-2003"), source)
        self.assertEqual(ripple.recorded_source(self.git, source), self.base)
        self.commit("more", {"src/a.cpp": "a2\n"})
        self.push("decomp-buka-2003")
        self.assertEqual(self.run_export(push=True), 0)
        self.assertEqual(git(self.origin, "rev-parse", "source-buka-2003^"), source)
        self.assertFalse(any((self.root / "build/ripple").glob("export-*/")))

    def test_an_export_without_a_local_branch_goes_on_top_of_origins(self):
        self.push("decomp-buka-2003")
        self.assertEqual(self.run_export(push=True), 0)
        source = self.git.commit("refs/heads/source-buka-2003")
        git(self.root, "branch", "-D", "source-buka-2003")
        self.commit("more", {"src/a.cpp": "a2\n"})
        self.assertEqual(self.run_export(push=False), 0)
        self.assertEqual(self.git.commit("refs/heads/source-buka-2003^"), source)

    def test_refuses_a_push_that_is_not_a_fast_forward(self):
        self.push("decomp-buka-2003")
        self.assertEqual(self.run_export(push=False), 0)
        other = Path(self.tmp.name) / "other"
        git(Path(self.tmp.name), "clone", "-q", str(self.origin), str(other))
        git(other, "checkout", "-q", "--orphan", "source-buka-2003")
        git(other, "-c", "user.name=T", "-c", "user.email=t@e", "commit", "-q",
            "--allow-empty", "-m", "someone else's source")
        git(other, "push", "-q", "origin", "source-buka-2003")
        self.generated.clear()
        with self.assertRaisesRegex(ripple.RippleError, "not be a fast-forward"):
            self.run_export(push=True)
        self.assertEqual(self.generated, [])

    def test_refuses_to_push_an_export_of_an_unpushed_decomp_commit(self):
        self.push("decomp-buka-2003")
        self.commit("lane work", {"src/a.cpp": "a2\n"})
        with self.assertRaisesRegex(ripple.RippleError, "push decomp-buka-2003 first"):
            self.run_export(push=True)

    def test_a_failed_check_puts_the_branch_back(self):
        self.assertEqual(self.run_export(push=False), 0)
        source = self.git.commit("refs/heads/source-buka-2003")
        self.commit("more", {"src/a.cpp": "a2\n"})
        self.assertEqual(self.run_export(push=False, runner=failed), 1)
        self.assertEqual(self.git.commit("refs/heads/source-buka-2003"), source)


class PublishTests(Repo):
    def test_exports_stack_and_repeating_one_changes_nothing(self):
        first = self.export(self.base)
        self.assertEqual(self.export(self.base), first)
        second = self.export(self.commit("more", {"src/a.cpp": "a2\n"}))
        self.assertEqual(git(self.root, "rev-parse", f"{second}^"), first)
        self.assertIn(PROVENANCE, git(self.root, "log", "-1", "--format=%B", second))

    def test_refuses_hand_made_checked_out_and_merge_branches(self):
        first = self.export(self.base)
        git(self.root, "branch", "by-hand", self.base)
        with self.assertRaisesRegex(ValueError, "not generated by homm1 clean"):
            self.export(self.base, branch="by-hand")
        with self.assertRaisesRegex(ValueError, "checked out at"):
            self.export(self.base, branch="decomp-buka-2003")
        git(self.root, "branch", "engine-buka-2003", first)
        self.commit("Add the branch graph", {ripple.CONFIG: CONFIG})
        with self.assertRaisesRegex(ValueError, "takes merges"):
            self.export(self.base, branch="engine-buka-2003")


class ConfigTests(unittest.TestCase):
    def test_the_repository_config_loads(self):
        graph = ripple.load_file(Path(__file__).resolve().parents[2])
        for key, variant in (("source", "source"), ("classic", "classic")):
            edge = graph.edge_into(key, "export")
            self.assertEqual((edge.up.key, edge.variant), ("decomp", variant))
            self.assertTrue(edge.checks)
        for branch, upstream in (("engine-buka-2003", "source"), ("new-world", "engine"),
                                 ("engine-te", "engine"), ("new-world-te", "new-world")):
            edge = graph.edge_into(branch, "merge")
            self.assertEqual(edge.up.key, upstream)
            self.assertTrue(edge.checks, branch)
            self.assertEqual(edge.own, ("README.md", "AGENTS.md"))

    def test_the_drawing_has_the_steps_of_the_graph(self):
        graph = ripple.load_file(Path(__file__).resolve().parents[2])
        self.assertEqual({(e.up.key, e.down.key): e.kind for e in graph.edges if e.kind != "none"},
                         branch_section.DRAWN)
        self.assertIn(branch_section.GENERATED, [(e.up.key, e.down.key) for e in graph.edges])
        for key, branch in graph.branches.items():
            drawn = branch_section.drawing(graph, key)
            for other in graph.branches.values():
                self.assertRegex(drawn, rf"(?<![\w-]){re.escape(other.ref)}(?![\w.-])")
            self.assertEqual(drawn.count("(you are here)"), 1)
            self.assertIn(f"{branch.ref} (you are here)", drawn)
            self.assertLessEqual(max(map(len, drawn.split("\n"))), 100)

    def test_the_arrows_meet(self):
        """Every | stands under what it leaves and over what it reaches."""
        graph = ripple.load_file(Path(__file__).resolve().parents[2])
        for key in graph.branches:
            lines = branch_section.drawing(graph, key).split("\n")
            for above, line, below in zip(lines, lines[1:], lines[2:] + [""]):
                for column, mark in enumerate(line):
                    if mark in "|v":
                        self.assertNotIn(above[column:column + 1], ("", " "), (key, line))
                        self.assertNotIn(below[column:column + 1], ("", " "), (key, line))

    def test_the_templates_and_the_readme_have_the_section(self):
        root = Path(__file__).resolve().parents[2]
        graph = ripple.load_file(root)
        for key, name in {"decomp": "README.md", **ripple.TEMPLATES}.items():
            text = (root / name).read_text()
            self.assertEqual(text, branch_section.applied(text, branch_section.section(graph, key)),
                             f"run `homm1 ripple readme {key} {name}`")

    def test_the_section_comes_first_and_once(self):
        graph = ripple.load_file(Path(__file__).resolve().parents[2])
        text = branch_section.section(graph, "engine")
        plain = "# Game\n\nAn engine.\n\n## Build\n\nmake\n\n## License\n\nFree.\n"
        first = plain.replace("## Build", text + "## Build")
        for old in (plain, first, plain.replace("## License", "## Branches\n\nOld.\n\n## License"),
                    first.replace("## License", text + "## License")):
            self.assertEqual(branch_section.applied(old, text), first)
        with self.assertRaises(ValueError):
            branch_section.applied("# Game\n", text)

    def test_refusals(self):
        with self.assertRaisesRegex(ripple.RippleError, "kind"):
            ripple.load('[branch.a]\nref = "a"\n[branch.b]\nref = "b"\n'
                        '[[edge]]\nfrom = "a"\nto = "b"\nkind = "copy"\n')
        with self.assertRaisesRegex(ripple.RippleError, "variant"):
            ripple.load('[branch.a]\nref = "a"\n[branch.b]\nref = "b"\n'
                        '[[edge]]\nfrom = "a"\nto = "b"\nkind = "merge"\nvariant = "classic"\n')
        with self.assertRaisesRegex(ripple.RippleError, "`own` belongs to a merge edge"):
            ripple.load('[branch.a]\nref = "a"\n[branch.b]\nref = "b"\n'
                        '[[edge]]\nfrom = "a"\nto = "b"\nkind = "export"\nown = ["x"]\n')
        with self.assertRaisesRegex(ripple.RippleError, "planned"):
            ripple.load('[branch.a]\n')
        graph = ripple.load(CONFIG)
        with self.assertRaisesRegex(ripple.RippleError, "takes no merge"):
            graph.edge_into("source", "merge")
        with self.assertRaisesRegex(ripple.RippleError, "planned"):
            graph.edge_into("later", "merge")
        with self.assertRaisesRegex(ripple.RippleError, "no branch 'port'"):
            graph.branch("port")


if __name__ == "__main__":
    unittest.main()
