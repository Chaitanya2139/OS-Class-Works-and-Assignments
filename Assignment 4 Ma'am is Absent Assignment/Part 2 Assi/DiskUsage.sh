echo "===== DISK USAGE REPORT ====="
echo "Generated on: $(date)"
echo

# 1. Filesystem usage summary
echo ">>> Filesystem Disk Usage:"
df -h
echo

# 2. Top Space-Consuming Directories
echo ">>> Top 10 Largest Directories (from /):"
du -ah / 2>/dev/null | sort -hr | head -10
echo

# 3. Monitor disk usage trend
echo ">>> Current Disk Consumption Summary:"
du -sh /* 2>/dev/null | sort -hr
echo

# 4. Suggest cleanup candidates
echo ">>> Files >100MB — Cleanup Candidates:"
find / -type f -size +100M 2>/dev/null | head -20
echo

# 5. Final Report Summary
echo "===== SUGGESTED ACTIONS ====="
echo "1. Remove temporary files from /tmp and /var/tmp."
echo "2. Archive large old files (>100MB)."
echo "3. Compress log files in /var/log."
echo "4. Clean unused docker images (if applicable)."
echo "5. Identify unnecessary large directories above."

echo
echo "===== REPORT COMPLETE ====="
echo "Generated on: $(date)"
echo "============================"