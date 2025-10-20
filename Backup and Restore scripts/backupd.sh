#!/bin/bash

# Usage check
if [ $# -ne 4 ]; then
    echo "Usage: $0 <source_dir> <backup_dir> <interval_secs> <max_backups>"
    exit 1
fi

SRC="$1"
BACKUPDIR="$2"
INTERVAL="$3"
MAX_BACKUPS="$4"

# Validate args
if [ ! -d "$SRC" ]; then
    echo "Error: Source directory '$SRC' not found."
    exit 1
fi

if ! [[ "$INTERVAL" =~ ^[0-9]+$ ]] || [ "$INTERVAL" -le 0 ]; then
    echo "Error: Interval must be a positive integer."
    exit 1
fi

if ! [[ "$MAX_BACKUPS" =~ ^[0-9]+$ ]] || [ "$MAX_BACKUPS" -le 0 ]; then
    echo "Error: Max backups must be a positive integer."
    exit 1
fi

mkdir -p "$BACKUPDIR"

timestamp() {
    date +"%Y-%m-%d-%H-%M-%S"
}

create_backup() {
    local ts
    ts=$(timestamp)
    local dest="$BACKUPDIR/$ts"
    cp -r "$SRC" "$dest"
    echo "Backup created: $dest"
}

trim_backups() {
    local backups
    backups=($(find "$BACKUPDIR" -mindepth 1 -maxdepth 1 -type d -name "*-*-*-*-*-*" | sort))
    local count=${#backups[@]}
    while [ "$count" -gt "$MAX_BACKUPS" ]; do
        rm -rf "${backups[0]}"
        backups=("${backups[@]:1}")
        count=${#backups[@]}
    done
}

# Track directory state
info_last="$BACKUPDIR/.directory-info.last"
info_new="$BACKUPDIR/.directory-info.new"

# Initial record
ls -lR "$SRC" > "$info_last"

# === Initial backup ==
create_backup
trim_backups

# === Watch for changes ===
while true; do
    sleep "$INTERVAL"
    ls -lR "$SRC" > "$info_new" 2>/dev/null

    if ! cmp -s "$info_last" "$info_new"; then
        create_backup
        trim_backups
        mv "$info_new" "$info_last"
    else
        rm -f "$info_new"
    fi
done

