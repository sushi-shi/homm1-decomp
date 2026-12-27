{
  description = "Heroes of Might and Magic (Buka 2003) reconstructed source";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/64c08a7ca051951c8eae34e3e3cb1e202fe36786";

  outputs = { self, nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
      release = pkgs.fetchurl {
        url = "https://github.com/sushi-shi/homm1-decomp/releases/download/toolchain-buka-2003-v2/homm1-toolchain-buka-2003-v2.tar.xz";
        sha256 = "ea8efe04f52f36e0371dd5dde77e25e552a2f221819a663ca39530b005b3713c";
      };
      toolchain = pkgs.runCommand "homm1-vc6-toolchain" { } ''
        mkdir -p $out
        tar xf ${release} -C $out
      '';
      wine = pkgs.wineWow64Packages.staging;
      # Each language runs under its descriptor's system locale (ru_RU.UTF-8
      # for Russian), so Wine shows its text in the language's code page.
      locales = pkgs.glibcLocales.override {
        allLocales = false;
        locales = map (name: "${(builtins.fromJSON (builtins.readFile (./locales + "/${name}"))).system_locale}/UTF-8")
          (builtins.filter (pkgs.lib.hasSuffix ".json") (builtins.attrNames (builtins.readDir ./locales)));
      };
      tools = [ pkgs.python3 wine pkgs.llvm pkgs.p7zip pkgs.unshield ];
      portTools = [
        pkgs.cmake pkgs.ninja pkgs.pkg-config pkgs.python3 pkgs.clang pkgs.gdb
        pkgs.sdl3 pkgs.xvfb-run pkgs.imagemagick
      ];
      environment = {
        HOMM1_TOOLCHAIN = "${toolchain}/toolchains";
        HOMM1_LOCALE_ARCHIVE = "${locales}/lib/locale/locale-archive";
        WINEDLLOVERRIDES = "mscoree,mshtml=";
      };
      # Runs play.py from the checkout it is started in (builds go to its
      # build/), else from this flake's own copy (builds go to the state folder).
      runner = name: target: pkgs.writeShellApplication {
        inherit name;
        runtimeInputs = tools;
        text = ''
          export HOMM1_TOOLCHAIN="${environment.HOMM1_TOOLCHAIN}"
          export HOMM1_LOCALE_ARCHIVE="${environment.HOMM1_LOCALE_ARCHIVE}"
          export WINEDLLOVERRIDES="${environment.WINEDLLOVERRIDES}"
          root="$PWD"
          if [ ! -f "$root/play.py" ] || [ ! -f "$root/build.json" ]; then
            root="${self}"
          fi
          exec python3 "$root/play.py" --target ${target} "$@"
        '';
      };
      # The native build (docs/port/README.md). Its tests run without game
      # data; the sanitized check builds with AddressSanitizer and UBSan.
      native = pkgs.stdenv.mkDerivation {
        pname = "homm1-native";
        version = "0";
        src = self;
        nativeBuildInputs = [ pkgs.cmake pkgs.ninja pkgs.pkg-config pkgs.python3 ];
        buildInputs = [ pkgs.sdl3 ];
        cmakeFlags = [ "-DCMAKE_BUILD_TYPE=RelWithDebInfo" ];
        doCheck = true;
        installPhase = ''
          install -Dm755 heroes $out/bin/homm1
          install -Dm755 heroes-editor $out/bin/homm1-editor
          install -Dm755 homm1-hlp2html $out/bin/homm1-hlp2html
        '';
        meta.mainProgram = "homm1";
      };
      sanitized = native.overrideAttrs (old: {
        pname = "homm1-native-sanitized";
        cmakeFlags = old.cmakeFlags ++ [ "-DHOMM1_SANITIZERS=ON" ];
        dontStrip = true;
        # The game ends with exit() from deep inside its loop, so leak
        # reports would be noise; the build sandbox also blocks LeakSanitizer.
        preCheck = "export ASAN_OPTIONS=detect_leaks=0";
      });
      # Without the optional fixes (docs/optional-fixes.md), which are on in
      # this branch.
      original-bugs = native.overrideAttrs (old: {
        pname = "homm1-native-original-bugs";
        cmakeFlags = old.cmakeFlags ++ [ "-DHOMM1_FIX_BUGS=OFF" ];
      });
      # The installable game: `heroes-te` and `heroes-te-editor` on the native
      # programs, with the player's game data laid out in the store when
      # `game` is given (nix/game.nix; README, "Install it on NixOS").
      # On new-world-te the programs are the Tournament Edition; its launchers,
      # desktop entries and icons carry `-te`, its saved games live in their
      # own per-user folder (homm1-te) and its settings in their own files
      # (heroes-te-LANG.cfg), so it installs beside the port's game.
      game = pkgs.lib.makeOverridable (import ./nix/game.nix {
        inherit pkgs native;
        runner = ./play.py;
      }) { stateName = "homm1-te"; edition = "te"; };
      # The game as a NixOS or home-manager option set, programs.homm1-te: the
      # port branch's flake declares programs.homm1 for the Buka edition, and
      # one system can import both modules.
      module = target: { config, lib, pkgs, ... }:
        let
          cfg = config.programs.homm1-te;
          package = cfg.package.override {
            inherit (cfg) game locale fixBugs;
            editor = cfg.editor.enable;
          };
        in {
          options.programs.homm1-te = {
            enable = lib.mkEnableOption "Heroes of Might and Magic, Tournament Edition (native port)";
            game = lib.mkOption {
              type = lib.types.nullOr lib.types.path;
              default = null;
              example = lib.literalExpression ''"''${homm1-game}/heroes.iso"'';
              description = ''
                Your copy of the game: its CD image, the CD, an installed game folder or a
                .zip/.7z/.rar of one, or a folder holding only the image. It is checked and its
                data laid out in the store on installation. If unset, set HOMM1_GAME when
                launching for the first time.
              '';
            };
            locale = lib.mkOption {
              type = lib.types.str;
              default = "ru";
              example = "en";
              description = "Language compiled into the programs (locales/<LANG>.json).";
            };
            fixBugs = lib.mkOption {
              type = lib.types.bool;
              default = true;
              description = "Whether to fix the bugs of the original in docs/optional-fixes.md.";
            };
            editor.enable = lib.mkOption {
              type = lib.types.bool;
              default = true;
              description = "Whether to install the scenario editor (heroes-te-editor).";
            };
            package = lib.mkOption {
              type = lib.types.package;
              default = self.packages.${pkgs.stdenv.hostPlatform.system}.default;
              defaultText = lib.literalMD "this flake's `packages.<system>.default`";
              description = "The game package; the options above are applied to it with `override`.";
            };
          };
          config = lib.mkIf cfg.enable (
            if target == "nixos"
            then { environment.systemPackages = [ package ]; }
            else { home.packages = [ package ]; });
        };
      # The browser build (nix/wasm.nix).
      wasm = import ./nix/wasm.nix { inherit pkgs; src = self; };
      # The native port for 64-bit Windows, cross-compiled (nix/windows.nix).
      windows = import ./nix/windows.nix { inherit pkgs; src = self; };
      # Its path tests and a player's start-up under Wine (nix/windows-checks.nix).
      windowsChecks = import ./nix/windows-checks.nix { inherit pkgs windows; };
      app = name: target: description: {
        type = "app";
        program = "${runner name target}/bin/${name}";
        meta.description = description;
      };
      play = app "homm1-play" "game" "Build HEROES.EXE and run it in a prepared Wine prefix";
      editor = app "homm1-editor" "editor"
        "Build the scenario editor EDITOR.EXE and run it in the game's Wine prefix";
    in {
      apps.${system} = {
        inherit play editor;
        default = self.apps.${system}.heroes-te;
        heroes-te = {
          type = "app";
          program = "${game}/bin/heroes-te";
          meta.description = "The native Tournament Edition; HOMM1_GAME=PATH (your Buka 2003 game) on first run";
        };
        original-bugs = {
          type = "app";
          program = "${game.override { fixBugs = false; }}/bin/heroes-te";
          meta.description = "The Tournament Edition without the optional fixes; HOMM1_GAME=PATH on first run";
        };
        heroes-te-editor = {
          type = "app";
          program = "${game}/bin/heroes-te-editor";
          meta.description = "The Tournament Edition's native scenario editor; HOMM1_GAME=PATH on first run";
        };
        native = {
          type = "app";
          program = "${native}/bin/homm1";
          meta.description = "The native game; pass --data DIR or set HOMM1_DATA";
        };
        native-editor = {
          type = "app";
          program = "${native}/bin/homm1-editor";
          meta.description = "The native scenario editor; pass --data DIR or set HOMM1_DATA";
        };
        web = {
          type = "app";
          program = "${wasm.serve}/bin/homm1-web";
          meta.description = "Serve the browser build on http://127.0.0.1:8000/ (or the port given)";
        };
        web-smoke = {
          type = "app";
          program = "${wasm.smoke}/bin/homm1-web-smoke";
          meta.description = "Drive the browser build headless on your game data (--data DIR)";
        };
        windows-smoke = {
          type = "app";
          program = "${windowsChecks.smoke}/bin/homm1-windows-smoke";
          meta.description = "Start the Windows build under Wine from a player's game folder (HOMM1_DATA=DIR)";
        };
      };
      packages.${system} = {
        inherit native sanitized original-bugs windows;
        default = game;
        wasm = wasm.site;
      };
      checks.${system} = {
        inherit native sanitized original-bugs windows;
        windows-tests = windowsChecks.tests;
        launcher = game;
      };
      nixosModules.default = module "nixos";
      homeManagerModules.default = module "home-manager";
      devShells.${system} = {
        # Everything: the Visual C++ 6 build under Wine, the native port
        # (CMake presets linux and windows), and Emscripten for the browser
        # build (preset wasm), whose library cache is kept writable in
        # ~/.cache/homm1-emscripten.
        default = pkgs.mkShell ({
          packages = tools ++ portTools ++ [ pkgs.emscripten ];
          shellHook = ''
            export EM_CACHE="''${XDG_CACHE_HOME:-$HOME/.cache}/homm1-emscripten"
            if [ ! -d "$EM_CACHE" ]; then
              mkdir -p "$(dirname "$EM_CACHE")"
              cp -r --no-preserve=mode ${pkgs.emscripten}/share/emscripten/cache "$EM_CACHE"
            fi
          '';
        } // environment);
        # The native port alone: CMake, a current compiler and SDL3, plus
        # Xvfb and ImageMagick for headless runs and screenshots.
        port = pkgs.mkShell {
          packages = portTools;
        };
      };
    };
}
