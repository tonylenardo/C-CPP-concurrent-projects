// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef GOLDREQANALIZER_HPP
#define GOLDREQANALIZER_HPP

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include "Assembler.hpp"
#include "Structs.hpp"

/// @brief Class that processes request and assembles data to
/// handle each individual number by a goldbach solver
class GoldReqAnalizer:public Assembler<reqRes_t, reqProcessed_t> {
 public:
  /// @brief constructor
  GoldReqAnalizer();
  /// @brief destructor
  ~GoldReqAnalizer();
  /// @brief main subrutine that will be done by the threads responsible
  /// of handling the sockets, meaning, client requests
  /// @return 1 on succesful execution
  int run() override;
  /// @brief Subrutine called after a request is consumed from the
  /// main server queue it assembles both the httpRequest and httResponse
  /// and then it delegates the job to handle request, in case of an
  /// valid request process it until the request
  /// is closed by protocol HTTP/1.0
  /// @param data variable of Socket type that is taken from serve's queue
  void consume(reqRes_t data) override;
  /// Separates the numbers and save them in the vector numbers.
  /// @author Adrián Rivas <adrian.rivas@ucr.ac.cr>
  /// @author Dario Murillo <dario.murrillo@ucr.ac.cr>
  /// @author Antony Picado <antony.picado@ucr.ac.cr>
  /// @author Sebastian Venegas <sebastian.venegas@ucr.ac.cr>
  void split(std::string str, char del, std::vector<int64_t> &numbers);
  /// Replace %2C (URI comma code) with commas
  void replaceString(std::string& uri);
  /// Counting variable that keeps track of the number of request it has received
  int64_t cont;
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// Sends the homepage as HTTP response
  void serveHomepage(HttpResponse& httpResponse);
};


#endif  // GOLDREQANALIZER_HPP
