// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
// Serial web server's initial code for parallelization

#include "HttpServer.hpp"
#include "GoldbachWebApp.hpp"
#include "HttpConnectionHandler.hpp"

// TODO(you): Register a signal handler for Ctrl+C and kill, and stop the server
// TODO(you): Make your signal handler to print the thread id running it

/// Start the web server
int main(int argc, char* argv[]) {
  // Create the web server
  HttpServer httpServer;
  // Create a factorization web application, and other apps if you want
  GoldbachWebApp goldbachWebApp;
  // Register the web application(s) with the web server
  httpServer.chainWebApp(&goldbachWebApp);

  // Run the web server
  return httpServer.run(argc, argv);
}

