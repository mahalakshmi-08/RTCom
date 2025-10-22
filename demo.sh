#!/bin/bash
set -e  # stop if any command fails

PROJECT_DIR="$(pwd)"
BUILD_DIR="$PROJECT_DIR/build"

echo "🚀 Starting RTCom Demo..."

# Step 1: Build
if [ ! -d "$BUILD_DIR" ]; then
    mkdir -p "$BUILD_DIR"
fi

cd "$BUILD_DIR"
cmake .. > /dev/null
make -j$(nproc)

# Step 2: Run server in background
echo "🛰️  Launching server..."
./rtcom_server > server_output.log 2>&1 &
SERVER_PID=$!
sleep 1

# Step 3: Run client (UDP mode demo)
echo "💬 Running client..."
./rtcom_client udp 127.0.0.1 9000 101 5 1000

# Step 4: Stop server
echo "🧹 Stopping server..."
kill $SERVER_PID || true
sleep 1

# Step 5: Show output logs
echo ""
echo "===== 🖥️  SERVER OUTPUT ====="
cat server_output.log

echo ""
echo "===== ✅ DEMO COMPLETE ====="
