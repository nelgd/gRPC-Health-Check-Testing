#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

#include <grpcpp/grpcpp.h>
#include <grpcpp/health_check_service_interface.h>
#include <grpcpp/ext/proto_server_reflection_plugin.h>

namespace {

std::atomic<bool> g_shutdown_requested{false};

void SignalHandler(int) {
  g_shutdown_requested.store(true);
}

} // namespace

int main(int argc, char** argv) {
  const std::string addr = (argc > 1) ? argv[1] : "0.0.0.0:50051";

  // 1) Enable the built-in/default Health service.
  grpc::EnableDefaultHealthCheckService(true);
  // (Optional) Enable reflection so you can introspect with generic tools.
  grpc::reflection::InitProtoReflectionServerBuilderPlugin();

  // 2) Build the server on the chosen address.
  grpc::ServerBuilder builder;
  builder.AddListeningPort(addr, grpc::InsecureServerCredentials());
  // (No user services for this demo—just health + reflection.)
  std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
  if (!server) {
    std::cerr << "Failed to start server on " << addr << "\n";
    return 1;
  }

  std::cout << "gRPC health server listening at " << addr << std::endl;

  // 3) Grab the health service interface and manage status transitions.
  auto* health = server->GetHealthCheckService();
  if (!health) {
    std::cerr << "HealthCheckService not available\n";
    return 1;
  }

  // Start NOT_SERVING until we’re ready.
  health->SetStatus("", grpc::health::ServingStatus::NOT_SERVING);

  // Simulate readiness checks (replace with real dependency checks).
  std::this_thread::sleep_for(std::chrono::milliseconds(300));
  health->SetStatus("", grpc::health::ServingStatus::SERVING);
  std::cout << "Health status set to SERVING\n";

  // 4) Handle SIGINT/SIGTERM for graceful shutdown.
  std::signal(SIGINT,  SignalHandler);
  std::signal(SIGTERM, SignalHandler);

  // Main loop: poll for shutdown requests.
  while (!g_shutdown_requested.load()) {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
  }

  std::cout << "Shutdown requested: flipping to NOT_SERVING and stopping...\n";
  health->SetStatus("", grpc::health::ServingStatus::NOT_SERVING);

  // Give any in-flight RPCs a moment to drain (no user RPCs in this demo).
  std::this_thread::sleep_for(std::chrono::milliseconds(200));
  server->Shutdown(); // Graceful stop
  std::cout << "Server stopped.\n";
  return 0;
}
