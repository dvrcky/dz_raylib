{
  description = "Highway simulation (raylib) development shell";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAll = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});

      # X11 / OpenGL development dependencies needed to build raylib's GLFW.
      graphicsLibs = pkgs: with pkgs; [
        libGL
        libx11
        libxrandr
        libxinerama
        libxcursor
        libxi
        libxext
      ];
    in
    {
      devShells = forAll (pkgs:
        let libs = graphicsLibs pkgs;
        in {
          default = pkgs.mkShell {
            packages = [ pkgs.cmake pkgs.ninja pkgs.git pkgs.pkg-config ] ++ libs;

            # nixpkgs' cmake does not discover dependencies from the Nix store on
            # its own, so point it at the include/lib directories explicitly.
            shellHook = ''
              export HIGHWAY_LINUX_DEV=1
              export CMAKE_INCLUDE_PATH="${pkgs.lib.makeSearchPathOutput "dev" "include" libs}"
              export CMAKE_LIBRARY_PATH="${pkgs.lib.makeSearchPathOutput "out" "lib" libs}"
            '';
          };

          # Cross-compile the Windows .exe from Linux with mingw-w64.
          # Usage: nix develop .#windows
          windows = (pkgs.mkShell.override { stdenv = pkgs.pkgsCross.mingwW64.stdenv; }) {
            packages = with pkgs.buildPackages; [ cmake ninja git ];
            shellHook = ''
              export HIGHWAY_WIN_DEV=1
            '';
          };
        });
    };
}
