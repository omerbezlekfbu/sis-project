#!/usr/bin/env bash
#
# push.sh - Push the application image to Docker Hub
#
# Pushes <APP_IMAGE>:<APP_TAG> (default: latest). If a version is given,
# the image is also tagged and pushed with that version.
#
# You must be logged in first:  docker login -u omerbezlekfbu
#
# Usage: ./scripts/push.sh            # push :latest
#        ./scripts/push.sh v0.1.0     # push :latest and :v0.1.0

set -euo pipefail

# Project root = one level above this script's folder
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if it exists
ENV_FILE="$PROJECT_ROOT/.env"
if [[ -f "$ENV_FILE" ]]; then
    # shellcheck disable=SC1090
    source "$ENV_FILE"
fi

# Default configuration (can be overridden in .env)
APP_IMAGE="${APP_IMAGE:-omerbezlekfbu/sis-project-app}"
APP_TAG="${APP_TAG:-latest}"
VERSION="${1:-}"

log() {
    echo "[push] $*"
}

die() {
    echo "[push] ERROR: $*" >&2
    exit 1
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[push] push.sh failed with exit code $exit_code" >&2
        echo "[push] Hint: if Docker Hub denied the push, run 'docker login' first" >&2
    fi
}
trap cleanup EXIT

main() {
    if [[ -n "$VERSION" && ! "$VERSION" =~ ^v[0-9]+\.[0-9]+(\.[0-9]+)?$ ]]; then
        die "version must look like v1.0 or v1.0.0 (got '$VERSION')"
    fi

    docker image inspect "$APP_IMAGE:$APP_TAG" >/dev/null 2>&1 \
        || die "image '$APP_IMAGE:$APP_TAG' not found, run ./scripts/start.sh first"

    log "Pushing '$APP_IMAGE:$APP_TAG'..."
    docker push "$APP_IMAGE:$APP_TAG"

    if [[ -n "$VERSION" ]]; then
        docker tag "$APP_IMAGE:$APP_TAG" "$APP_IMAGE:$VERSION"
        log "Pushing '$APP_IMAGE:$VERSION'..."
        docker push "$APP_IMAGE:$VERSION"
    fi

    log "Done: https://hub.docker.com/r/$APP_IMAGE"
}

main "$@"
