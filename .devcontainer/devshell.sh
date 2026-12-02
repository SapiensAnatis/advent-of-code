# Load the workspace's .envrc through direnv.
#
# direnv normally loads from its prompt hook, but VS Code's env probe never draws a prompt,
# so do one explicit export here. Terminals then inherit that env, and the hook keeps it
# current: it sees DIRENV_DIR already matches, and reloads only if watched files change.
eval "$(direnv hook bash)"
 
[[ -v DIRENV_DIR ]] && return 0
 
if [[ ! -v PROJECT_DIR ]]; then
  PROJECT_DIR=$(find /workspaces -mindepth 2 -maxdepth 2 -name .envrc -printf '%h\n' -quit 2>/dev/null)
fi
[[ -n $PROJECT_DIR ]] || return 0
 
eval "$(cd "$PROJECT_DIR" && direnv export bash 2>/dev/null)"