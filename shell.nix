let
        nixpkgs = fetchTarball "https://github.com/NixOS/nixpkgs/tarball/nixos-26.11";
        pkgs = import nixpkgs { config = {}; overlays = []; };
in
pkgs.mkShell {
        packages = with pkgs; [
		gdb
		lldb
		cmake
		sdl3
        ];
        shellHook = ''
                echo Welcome to C
        '';
}
