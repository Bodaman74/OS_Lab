# ==========================================================
# Makefile for Backup System By AbdelRahman Elsayed ID:3953
# ==========================================================

SRC_DIR := source
BACKUP_DIR := backups
INTERVAL := 10
MAX_BACKUPS := 5

.PHONY: all backup restore clean

# Default 
all: backup

# Run backup 
backup:
	@echo "Starting backup daemon..."
	@if [ ! -d "$(BACKUP_DIR)" ]; then \
		echo "Creating backup directory: $(BACKUP_DIR)"; \
		mkdir -p "$(BACKUP_DIR)"; \
	fi
	@bash ./backupd.sh "$(SRC_DIR)" "$(BACKUP_DIR)" "$(INTERVAL)" "$(MAX_BACKUPS)"

# Run restore 
restore:
	@echo "Starting restore interface..."
	@bash ./restore.sh "$(SRC_DIR)" "$(BACKUP_DIR)"

# Clean all backups
clean:
	@echo "Cleaning all backups..."
	@rm -rf "$(BACKUP_DIR)"/*
	@echo "Cleanup complete."

# Help message
help:
	@echo "Available targets:"
	@echo "  make       - Start backup daemon"
	@echo "  make backup - Start backup daemon" 
	@echo "  make restore - Start restore interface"
	@echo "  make clean   - Remove all backups"
	@echo "  make help    - Show this help message"
