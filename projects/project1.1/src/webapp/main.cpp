// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
// Serial web server's initial code for parallelization

#include <csignal>
#include <iostream>

#include "HttpServer.hpp"
#include "GoldbachWebApp.hpp"
#include "HttpConnectionHandler.hpp"

/// @brief  Handles signal to kill or interrupt the program
/// @param signalNum 
void signalHandler(int signalNum) {
  (void)signalNum;
  // Log?
  // Preguntar al profe thread id?
  std::cout << "Interrupt signal from " << getpid() << std::endl;
  HttpServer::getInstance().stop();
}

/// Start the web server
int main(int argc, char* argv[]) {
  // Create a factorization web application, and other apps if you want
  GoldbachWebApp goldbachWebApp;
  // Register the web application(s) with the web server
  HttpServer::getInstance().chainWebApp(&goldbachWebApp);
  // signal to kill or interrupt program
  signal(SIGINT, signalHandler);
  signal(SIGTERM, signalHandler);
  // Run the web server
  HttpServer::getInstance().run(argc, argv);
  return 0;
}
