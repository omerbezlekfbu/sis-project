#!/usr/bin/env bash
#
# stop.sh - Stop the Student Information System
#
# Stops and removes the application and database containers
# and removes the Docker network. The data volume is kept,
# so the student records are still there on the next start.
# (Use reset.sh to remove the volume as well.)
#
# Usage: ./scripts/stop.sh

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
NETWORK_NAME="${NETWORK_NAME:-sis-network}"
DB_CONTAINER="${DB_CONTAINER:-sis-db}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"

log() {
    echo "[stop] $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[stop] stop.sh failed with exit code $exit_code" >&2
    fi
}
trap cleanup EXIT

remove_container() {
    local name="$1"
    if docker container inspect "$name" >/dev/null 2>&1; then
        docker rm -f "$name" >/dev/null
        log "Container '$name' stopped and removed"
    else
        log "Container '$name' not found, skipping"
    fi
}

remove_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        docker network rm "$NETWORK_NAME" >/dev/null
        log "Network '$NETWORK_NAME' removed"
    else
        log "Network '$NETWORK_NAME' not found, skipping"
    fi
}

main() {
    log "Stopping Student Information System..."
    remove_container "$APP_CONTAINER"
    remove_container "$DB_CONTAINER"
    remove_network
    log "Stopped. The data volume was kept."
}

main "$@"
