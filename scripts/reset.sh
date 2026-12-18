#!/usr/bin/env bash
#
# reset.sh - Remove everything the Student Information System created
#
# Runs stop.sh (containers + network) and then deletes the data volume.
# ALL STUDENT DATA IS LOST. With --all the application image is removed too.
#
# Usage: ./scripts/reset.sh            # asks for confirmation
#        ./scripts/reset.sh --yes      # no question (for scripts)
#        ./scripts/reset.sh --yes --all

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
VOLUME_NAME="${VOLUME_NAME:-sis-db-data}"
APP_IMAGE="${APP_IMAGE:-omerbezlekfbu/sis-project-app}"
APP_TAG="${APP_TAG:-latest}"

ASSUME_YES=false
REMOVE_IMAGE=false

log() {
    echo "[reset] $*"
}

die() {
    echo "[reset] ERROR: $*" >&2
    exit 1
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[reset] reset.sh failed with exit code $exit_code" >&2
    fi
}
trap cleanup EXIT

parse_args() {
    local arg
    for arg in "$@"; do
        case "$arg" in
            -y | --yes) ASSUME_YES=true ;;
            --all) REMOVE_IMAGE=true ;;
            -h | --help)
                echo "Usage: $0 [--yes] [--all]"
                exit 0
                ;;
            *) die "unknown option '$arg' (use --yes and/or --all)" ;;
        esac
    done
}

confirm() {
    if [[ "$ASSUME_YES" == true ]]; then
        return 0
    fi
    local answer=""
    read -r -p "[reset] This deletes ALL student data in '$VOLUME_NAME'. Continue? [y/N] " answer || true
    [[ "$answer" == "y" || "$answer" == "Y" ]]
}

main() {
    parse_args "$@"

    if ! confirm; then
        log "Cancelled, nothing was removed."
        exit 0
    fi

    "$SCRIPT_DIR/stop.sh"

    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        docker volume rm "$VOLUME_NAME" >/dev/null
        log "Volume '$VOLUME_NAME' removed (all data deleted)"
    else
        log "Volume '$VOLUME_NAME' not found, skipping"
    fi

    if [[ "$REMOVE_IMAGE" == true ]]; then
        if docker image inspect "$APP_IMAGE:$APP_TAG" >/dev/null 2>&1; then
            docker image rm "$APP_IMAGE:$APP_TAG" >/dev/null
            log "Image '$APP_IMAGE:$APP_TAG' removed"
        else
            log "Image '$APP_IMAGE:$APP_TAG' not found, skipping"
        fi
    fi

    log "Reset complete. Run ./scripts/start.sh to start again."
}

main "$@"
