#!/bin/bash

# Auto-monitor script for ArtPlus project
# Runs continuously to detect and recover from failures

# Check if we're in the right directory
cd "H:/Desktop/ArtPlus" || exit 1

# Start the auto-monitor agent
echo "Iniciando monitor automático para ArtPlus..."
python -m scripts.auto_monitor --start

# Monitor loop
while true; do
    # Check status
    status=$(python -m scripts.auto_monitor --status 2>&1)
    
    # If error detected
    if echo "$status" | grep -q "ERROR"; then
        echo "Erro detectado: $status"
        python -m scripts.auto_monitor --recover
        sleep 5
    elif echo "$status" | grep -q "RECOVERING"; then
        echo "Recuperando de falha anterior..."
        sleep 10
    else
        echo "Tudo OK - $status"
    fi
    
    # Sleep for 5 minutes before next check
    sleep 300
done