// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef FACTWEBAPP_HPP
#define FACTWEBAPP_HPP

#include <inttypes.h>
#include <thread>
#include <string>
#include <vector>

#include "HttpApp.hpp"
#include "HttpDispatcher.hpp"
#include "GoldbachCalculator.hpp"
#include "GoldbachPacker.hpp"
#include "GoldbachWebApp.hpp"
#include "GoldReqAnalizer.hpp"
#include "Queue.hpp"

/**
* @brief A web application that calculates prime factors
*/
class GoldbachWebApp : public HttpApp {
  /// Objects of this class cannot be copied
  DISABLE_COPY(GoldbachWebApp);

 public:
  /// Constructor
  GoldbachWebApp(std::string ID);
  /// Destructor
  ~GoldbachWebApp();
  /// Called by the web server when the web server is started
  void start() override;
  /// Called when the web server stops, in order to allow the web application
  /// clean up and finish as well
  void stop() override;
  /// Thread team of goldbach calculators
  int64_t calculator_count = std::thread::hardware_concurrency();
  std::vector<GoldbachCalculator*> calculators;
  /// Object that will take the request of the dispatcher and 
  /// will enqueue in the goldbach application 
  GoldReqAnalizer* goldbachAnalizer;
  /// Queue of consume of the Goldbach Analizer.
  Queue<reqProcessed_t>* appQueue;
  GoldbachPacker* goldbachPacker;

 protected:
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// Sends the homepage as HTTP response
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);
  /// Handle a HTTP request that starts with "/fact"
  /// @return true if the factorization was handled, false if it must be
  /// handled by another application
  bool serveGoldbach(HttpRequest& httpRequest, HttpResponse& httpResponse);
  /// handle request does nothing, it's declared because is a pure virtual method
  bool handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) override;
 private:
  /// Stores current vector position
  /// Handle a HTTP request that starts with "/fact"
  /// @return true if the factorization was handled, false if it must be
  /// handled by another application
  bool serveGoldbachGetURI(HttpRequest& httpRequest
    , std::vector<int64_t> &numbers);
  /// Prints error message in HTML if number was invalid
  void printError(HttpResponse& httpResponse);
  /// Separates the numbers and save them in the vector numbers.
  /// @author Adrián Rivas <adrian.rivas@ucr.ac.cr>
  /// @author Dario Murillo <dario.murrillo@ucr.ac.cr>
  /// @author Antony Picado <antony.picado@ucr.ac.cr>
  /// @author Sebastian Venegas <sebastian.venegas@ucr.ac.cr>
  void split(std::string str, char del, std::vector<int64_t> &numbers);
  /// Replace %2C (URI comma code) with commas
  void replaceString(std::string& uri);
  /// Give response
  void serveGoldbachResponse(HttpResponse& httpResponse
    , std::vector<int64_t> numbers
    , std::vector<int64_t> results
    , std::vector<int64_t> sums);
  /// Give response, special case
  void responseNegativeNumber(HttpResponse& httpResponse
    , size_t i
    , std::vector<int64_t> numbers
    , std::vector<int64_t> results
    , std::vector<int64_t> sums
    , int &position);
};

#endif  // FACTWEBAPP_HPP
