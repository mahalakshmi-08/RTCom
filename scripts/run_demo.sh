#!/usr/bin/env bash
set -e

# create logs directory
mkdir -p logs

# build
mkdir -p build
cd build
cmake ..
make

echo "Starting server in background..."
./rtcom_server  &
SERVER_PID=$!

sleep 1

echo "Starting a UDP client that sends 10 packets..."
./rtcom_client udp 127.0.0.1 9000 1 10 500

echo "Starting a TCP client that sends 5 packets..."
./rtcom_client tcp 127.0.0.1 9001 2 5 700

echo "Kill server..."
kill $SERVER_PID || true
wait $SERVER_PID 2>/dev/null || true

echo "Demo finished. Check logs/rtcom_udp.log, logs/rtcom_tcp.log, logs/rtcom_client.log"
