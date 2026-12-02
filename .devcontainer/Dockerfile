FROM mcr.microsoft.com/devcontainers/base:debian
 
ARG USERNAME=vscode
 
# Single-user Nix owned by the dev user, so no daemon is needed in the container.
RUN apt-get update \
 && apt-get install -y --no-install-recommends xz-utils \
 && rm -rf /var/lib/apt/lists/* \
 && mkdir -m 0755 /nix && chown ${USERNAME} /nix
 
USER ${USERNAME}
ENV USER=${USERNAME}
RUN curl -fsSL https://nixos.org/nix/install | sh -s -- --no-daemon \
 && mkdir -p ~/.config/nix \
 && echo "experimental-features = nix-command flakes" >> ~/.config/nix/nix.conf
ENV PATH=/home/${USERNAME}/.nix-profile/bin:${PATH}
 
# direnv + nix-direnv (cached, GC-rooted `use flake`). Anything under /workspaces is
# trusted, so no `direnv allow` is needed in a fresh codespace.
RUN nix profile install nixpkgs#direnv nixpkgs#nix-direnv \
 && mkdir -p ~/.config/direnv \
 && echo 'source $HOME/.nix-profile/share/nix-direnv/direnvrc' > ~/.config/direnv/direnvrc \
 && printf '[whitelist]\nprefix = ["/workspaces"]\n' > ~/.config/direnv/direnv.toml
 
# Pre-populate the store with the devShell's closure.
# This layer is only rebuilt when flake.nix / flake.lock change.
# If your flake imports other local files (e.g. ./nix/*.nix), COPY those too.
COPY --chown=${USERNAME} flake.nix flake.lock /tmp/flake/
RUN nix develop /tmp/flake --profile /home/${USERNAME}/.cache/devshell-profile --command true
 
# Hook direnv into every interactive bash, and load the workspace env once for
# VS Code's probe, which builds the environment for the server and extensions (Ionide).
COPY --chown=${USERNAME} .devcontainer/devshell.sh /home/${USERNAME}/.devshell.sh
RUN echo '[ -f ~/.devshell.sh ] && . ~/.devshell.sh' >> ~/.bashrc
 