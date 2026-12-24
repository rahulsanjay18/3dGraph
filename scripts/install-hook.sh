#!/bin/bash
# Installs a git pre-push hook that runs scripts/check.sh, so nothing is pushed with failing core tests.
set -e
root="$(git -C "$(dirname "$0")" rev-parse --show-toplevel)"
printf '#!/bin/bash\nexec "%s/scripts/check.sh"\n' "$root" > "$root/.git/hooks/pre-push"
chmod +x "$root/.git/hooks/pre-push"
echo "pre-push hook installed"
