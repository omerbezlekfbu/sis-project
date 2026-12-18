#!/usr/bin/env bash
#
# status.sh - Show the status of the Student Information System
#
# Prints the state of the containers, network, volume and image,
# and checks whether PostgreSQL accepts connections.
#
# Usage: ./scripts/status.sh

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
POSTGRES_DB="${POSTGRES_DB:-sis_db}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
NETWORK_NAME="${NETWORK_NAME:-sis-network}"
VOLUME_NAME="${VOLUME_NAME:-sis-db-data}"
DB_CONTAINER="${DB_CONTAINER:-sis-db}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"
APP_IMAGE="${APP_IMAGE:-omerbezlekfbu/sis-project-app}"
APP_TAG="${APP_TAG:-latest}"

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[status] status.sh failed with exit code $exit_code" >&2
    fi
}
trap cleanup EXIT

row() {
    printf '  %-12s %-40s %s\n' "$1" "$2" "$3"
}

container_state() {
    docker inspect -f '{{.State.Status}}' "$1" 2>/dev/null || echo "not created"
}

exists() {
    # Usage: exists <network|volume|image> <name>
    if docker "$1" inspect "$2" >/dev/null 2>&1; then
        echo "exists"
    else
        echo "missing"
    fi
}

main() {
    if ! docker info >/dev/null 2>&1; then
        echo "[status] Docker daemon is not running" >&2
        exit 1
    fi

    echo "Student Information System - status"
    echo
    row "TYPE" "NAME" "STATE"
    row "container" "$DB_CONTAINER" "$(container_state "$DB_CONTAINER")"
    row "container" "$APP_CONTAINER" "$(container_state "$APP_CONTAINER")"
    row "network" "$NETWORK_NAME" "$(exists network "$NETWORK_NAME")"
    row "volume" "$VOLUME_NAME" "$(exists volume "$VOLUME_NAME")"
    row "image" "$APP_IMAGE:$APP_TAG" "$(exists image "$APP_IMAGE:$APP_TAG")"
    echo

    if [[ "$(container_state "$DB_CONTAINER")" == "running" ]] &&
        docker exec "$DB_CONTAINER" \
            pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "Database: accepting connections"
    else
        echo "Database: not available"
    fi
}

main "$@"
