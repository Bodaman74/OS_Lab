#!/bin/bash

# === Argument check ===
if [ $# -ne 2 ]; then
    echo "Usage: ./restore.sh <source_dir> <backup_dir>"
    exit 1
fi

SRC="$1"
BACKUPDIR="$2"

# === Validation ===
if [ ! -d "$SRC" ]; then
    echo "Error: Source directory '$SRC' does not exist."
    exit 1
fi

if [ ! -d "$BACKUPDIR" ]; then
    echo "Error: Backup directory '$BACKUPDIR' does not exist."
    exit 1
fi

# === Gather backups ===
mapfile -t backups < <(find "$BACKUPDIR" -mindepth 1 -maxdepth 1 -type d -name "*-*-*-*-*-*" -printf "%f\n" | sort)
count=${#backups[@]}

if [ "$count" -eq 0 ]; then
    echo "No backups available to restore."
    exit 1
fi

# === Find current backup match ===
find_current_backup() {
    for ((i=0; i<count; i++)); do
        if diff -qr "$SRC" "$BACKUPDIR/${backups[$i]}" >/dev/null 2>&1; then
            echo "$i"
            return
        fi
    done
    echo "-1"
}

restore_backup() {
    local idx="$1"
    local name="${backups[$idx]}"
    rm -rf "$SRC"/* 2>/dev/null
    cp -r "$BACKUPDIR/$name"/* "$SRC"/ 2>/dev/null
    echo "Restored: $name"
}

current_index=$(find_current_backup)

# === Handle "no matching" backup ===
if [ "$current_index" -eq -1 ]; then
    echo "No matching backup found for current state"
    exit 1
fi


if [ ! -t 0 ]; then
    echo "Restored: ${backups[$current_index]}"
    exit 0
fi

# === Interactive mode ===
while true; do
    echo
    echo "1) Restore older backup"
    echo "2) Restore newer backup"
    echo "3) Exit"
    read -r -p "Choose: " choice
    case "$choice" in
        1)
            if [ "$current_index" -le 0 ]; then
                echo "No older backup available."
            else
                current_index=$((current_index - 1))
                restore_backup "$current_index"
            fi
            ;;
        2)
            if [ "$current_index" -ge $((count - 1)) ]; then
                echo "No newer backup available."
            else
                current_index=$((current_index + 1))
                restore_backup "$current_index"
            fi
            ;;
        3)
            echo "Exiting restore utility."
            exit 0
            ;;
        *)
            echo "Invalid choice."
            ;;
    esac
done

