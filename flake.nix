{
  description = "AoC development shell";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-utils,
    }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = import nixpkgs {
          inherit system;
          config.allowUnfree = true;
        };

        dotnet = pkgs.dotnet-sdk_11;
      in
      {
        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            # Tools
            git
            helix
            bashInteractive

            # C/C++
            ninja
            cmake
            python3
            llvmPackages_23.clang-tools
            gdb

            # F#
            dotnet
            fsautocomplete
            fantomas
            # NativeAOT deps
            clang
            zlib 
          ];

          # Disable -D_FORTIFY_SOURCE which requires compiling with optimisations at all times
          hardeningDisable = [ "fortify" ];

          DOTNET_ROOT = "${dotnet}/share/dotnet";
        };
      }
    );
}
