#!/usr/bin/env bash
#
# stop.sh - Stop the Student Information System
#
# Stops and removes the application and database containers
# and removes the Docker network. The data volume is kept.
#
# Usage: ./scripts/stop.sh

set -euo pipefail

# Project root = one level above this script's folder
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if it exists
if [[ -f "$PROJECT_ROOT/.env" ]]; then
    # shellcheck disable=SC1091
    source "$PROJECT_ROOT/.env"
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
        log "ERROR: stop.sh failed with exit code $exit_code"
    fi
}
trap cleanup EXIT

main() {
    log "Stopping Student Information System..."
    log "App container: $APP_CONTAINER"
    log "DB container:  $DB_CONTAINER"
    log "Network:       $NETWORK_NAME"

    # TODO: stop and remove application container if it exists
    # TODO: stop and remove PostgreSQL container if it exists
    # TODO: remove Docker network if it exists
    # NOTE: the data volume is NOT removed here (see reset.sh)

    log "Skeleton only - stop steps will be added in Week 2."
}

main "$@"
