#!/bin/bash

# run_sweep.sh
echo "# Benchmark Results" > results.md
echo "Running sweep for pool sizes: 1, 4, 8, 16, 32, 64"

for pool in 1 4 8 16 32 64; do
    echo "======================================"
    echo "Running benchmark with pool size $pool"
    echo "======================================"
    echo "## Pool Size: $pool" >> results.md
    echo '```' >> results.md
    
    # Start server
    ../server --port 8080 --pool-size $pool &
    SERVER_PID=$!
    sleep 1
    
    # Run wrk and append to results
    wrk -t4 -c50 -d10s http://localhost:8080/ >> results.md
    
    # Close code block
    echo '```' >> results.md
    echo "" >> results.md
    
    # Kill server
    kill $SERVER_PID
    sleep 1
done

echo "Sweep completed."
