let
        nixpkgs = fetchTarball "https://github.com/NixOS/nixpkgs/tarball/nixos-26.11";
        pkgs = import nixpkgs { config = {}; overlays = []; };
	tools = with pkgs; [ 
		gdb 
		lldb 
		rr 
		clang-tools 
		pre-commit 
	];
	buildTools = with pkgs; [
		cmake
		sdl3
		gtest
		gbenchmark
		ninja
		clang
	];
in
pkgs.mkShell {
        packages = tools ++ buildTools;
        shellHook = ''
                echo Welcome to C
        '';
}
