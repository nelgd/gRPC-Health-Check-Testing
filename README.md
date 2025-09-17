# gRPC-Health-Check-Testing

### Testing gRPC Health Check Implementation for the Catena Project

A minimal C++ gRPC server that exposes only the standard `grpc.health.v1.Health`
service so you can test Kubernetes/Docker health checks.

## Build

```bash
# 1) Configure + build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 2) Run
./build/health_server            # listens on 0.0.0.0:50051
# or
./build/health_server 127.0.0.1:50051