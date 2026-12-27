"""The classic view: the generated source with its text spelled out.

The source tree names every piece of game text by catalog ID
(`localization::Tr("id")`, `localization::Chars("id")`), and its build
resolves them for the selected language. The classic tree resolves them once,
for the retail program's language (Russian): each reference becomes that text
as a readable UTF-8 literal, and the resource script carries its strings and
language under a UTF-8 code page. The enum and integer model of the source
tree is unchanged.

The tree builds like the source tree, in its one language. VC6 copies literal
bytes, so the tree's build.py gives the compiler a copy in which every
character outside ASCII is spelled as its Windows-1251 byte; the code page comes
from the language's descriptor, the only file of locales/ the tree keeps.
`homm1 clean --verify` checks the files against the source tree's compiler input
token by token (verify.classic_equivalence) and runs the build.
"""

from __future__ import annotations

import json
import re

from homm1.graph.catalog import RESOURCE_LANGUAGE, RESOURCE_SUBLANGUAGE, Catalog

#: Escapes that keep a rendered literal on one line and unambiguous.
_ESCAPES = {"\n": "\\n", "\t": "\\t", "\r": "\\r", '"': '\\"', "\\": "\\\\"}


def readable_literal(value: str) -> str:
    """A C string literal that shows `value` as text; controls stay escaped
    (fixed-width octal, so a following digit is never absorbed)."""
    out = []
    for ch in value:
        if ch in _ESCAPES:
            out.append(_ESCAPES[ch])
        elif ord(ch) < 32 or ord(ch) == 127:
            out.append("\\%03o" % ord(ch))
        else:
            out.append(ch)
    return '"' + "".join(out) + '"'


def readable_initializer(value: str) -> str:
    """The character array initializer of a fixed-width `value` (a string
    literal would add a terminator that the array has no room for)."""
    return "{" + ", ".join("'\\''" if ch == "'" else f"'{readable_literal(ch)[1:-1]}'"
                           for ch in value) + "}"


def resource_literal(value: str) -> str:
    """An RC string literal: `""` doubles a quote, newlines stay `\\n`."""
    return '"' + value.replace('"', '""').replace("\n", "\\n").replace("\t", "\\t") + '"'


def resource_language(catalog: Catalog, locale: str) -> dict[str, str]:
    """The values the rendered resource script gives its LANGUAGE operands."""
    language = catalog.locale(locale).resource_language
    return {RESOURCE_LANGUAGE: f"0x{language & 0x3ff:02x}",
            RESOURCE_SUBLANGUAGE: f"0x{language >> 10:x}"}


def render_cpp(text: str, catalog: Catalog, locale: str) -> str:
    """Catalog references as readable literals of `locale`."""
    messages = catalog.messages(locale)
    out = text
    for start, end, key, method in reversed(list(catalog.typed_calls(text))):
        spell = readable_initializer if method == "Chars" else readable_literal
        out = out[:start] + spell(messages[key]) + out[end:]
    return out


def render_rc(text: str, catalog: Catalog, locale: str) -> str:
    messages = catalog.messages(locale)
    out = text
    for start, end, key, method in reversed(list(catalog.typed_calls(text))):
        if method != "Tr":
            raise ValueError("character arrays are not resource strings")
        out = out[:start] + resource_literal(messages[key]) + out[end:]
    for symbol, value in resource_language(catalog, locale).items():
        out = re.sub(r"\b" + symbol + r"\b", value, out)
    return "#pragma code_page(65001)\n\n" + out


def descriptor(files: dict[str, bytes], locale: str) -> dict[str, bytes]:
    """locales/<locale>.json without the keyboard table, which is in the code."""
    name = f"locales/{locale}.json"
    fields = json.loads(files[name])
    kept = {key: fields[key] for key in ("name", "codepage", "system_locale")}
    return {name: (json.dumps(kept, indent=2, ensure_ascii=False) + "\n").encode()}


def one_language(name: str, text: str, locale: str) -> str:
    """A Visual Studio project or solution with `locale` as its only
    configuration."""
    if name.endswith(".sln"):
        return "".join(line for line in text.splitlines(keepends=True)
                       if "|Win32" not in line or f"{locale}|Win32" in line)
    return re.sub(r'(?ms)^ *<ProjectConfiguration Include="(\w+)\|Win32">.*?</ProjectConfiguration>\r?\n',
                  lambda m: m.group(0) if m.group(1) == locale else "", text)
