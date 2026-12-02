#!/usr/bin/env bash
#
# start.sh - Start the Student Information System
#
# Creates the Docker network and volume, starts PostgreSQL,
# waits for database readiness, builds the application image
# and runs the application container.
#
# Usage: ./scripts/start.sh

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
VOLUME_NAME="${VOLUME_NAME:-sis-db-data}"
DB_CONTAINER="${DB_CONTAINER:-sis-db}"
APP_IMAGE="${APP_IMAGE:-omerbezlekfbu/sis-project-app}"

log() {
    echo "[start] $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "ERROR: start.sh failed with exit code $exit_code"
    fi
}
trap cleanup EXIT

main() {
    log "Starting Student Information System..."
    log "Network:      $NETWORK_NAME"
    log "Volume:       $VOLUME_NAME"
    log "DB container: $DB_CONTAINER"
    log "App image:    $APP_IMAGE"

    # TODO (#5): create Docker network if it does not exist (idempotent)
    # TODO (#5): create named volume if it does not exist (idempotent)
    # TODO (#5): start PostgreSQL container
    # TODO (#5): wait for database readiness with pg_isready
    # TODO (#4): build application image
    # TODO: run application container on the same network

    log "Skeleton only - orchestration steps will be added in Week 2."
}

main "$@"
