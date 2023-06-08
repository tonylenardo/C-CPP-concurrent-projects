// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>

#include "GoldbachWebApp.hpp"
#include "GoldReqAnalizer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "GoldbachCalculator.hpp"

GoldbachWebApp::GoldbachWebApp(std::string ID):HttpApp(ID) {
}

GoldbachWebApp::~GoldbachWebApp() {
}

void GoldbachWebApp::start() {
  try {
    this->appQueue = new Queue<reqProcessed_t>();
    this->goldbachAnalizer = new GoldReqAnalizer();
    this->goldbachAnalizer->setConsumingQueue(this->getQueue());
    this->goldbachAnalizer->setProducingQueue(this->appQueue);
    this->calculators.resize(this->calculator_count);
    for (int64_t index = 0; index < this->calculator_count; ++index) {
      this->calculators[index] = new GoldbachCalculator();
      this->calculators[index]->setConsumingQueue(this->goldbachAnalizer->getProducingQueue()); 
    }
    //this->goldbachAnalizer->setProducingQueue
    this->goldbachAnalizer->startThread();
    for (int64_t index = 0; index < this->calculator_count; ++index) {
      this->calculators[index]->startThread();
    }
    
    //packing?
  } catch (const std::runtime_error& error) {
    std::cerr << "error: " << error.what() << std::endl;
    stop();
  }
}

void GoldbachWebApp::stop() {
  this->goldbachAnalizer->waitToFinish();
  for (int64_t index = 0; index < this->calculator_count; ++index) {
    this->calculators[index]->waitToFinish();
  }
  delete this->appQueue;
  delete this->goldbachAnalizer;
  for (int64_t index = 0; index < this->calculator_count; ++index) {
    delete this->calculators[index];
  }
}

bool GoldbachWebApp::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  (void) httpRequest;
  (void) httpResponse;
  return true;
}

#if 1
bool GoldbachWebApp::serveHomepage(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void)httpRequest;

    // Set HTTP response metadata (headers)
    httpResponse.setHeader("Server", "AttoServer v1.1");
    httpResponse.setHeader("Content-type", "text/html; charset=ascii");

    // Build the body of the response
    std::string title = "Goldbach";
    httpResponse.body() << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
    << "  <title>" << title << "</title>\n"
    << "  <style>body {font-family: monospace}</style>\n"
    << "  <h1>" << title << "</h1>\n"
    << "  <form method=\"get\" action=\"/goldbach\">\n"
    << "    <label for=\"numbers\">Numbers</label>\n"
    << "    <input type=\"text\" name=\"numbers\" required/>\n"
    << "    <button type=\"submit\">Goldbach sums</button>\n"
    << "  </form>\n"
    << "</html>\n";

  // Send the response to the client (user agent)
  httpResponse.send();
  // 3 = homepage
  return 3;
}
#endif

bool GoldbachWebApp::serveGoldbach(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void)httpRequest;

  // Set HTTP response metadata (headers)
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  /// Vector of numbers to calculate
  std::vector<int64_t> numbers;
  /// Vector of results received from calculator
  std::vector<int64_t> results;
  /// Vector of total goldbach sums
  std::vector<int64_t> sums;

  // TODO(tony) Este trabajo lo hace GoldbachAnalizer
  //if (this->serveGoldbachGetURI(httpRequest, numbers)) { // TODO(tony)cambiar parametros de funcion.
    GoldbachCalculator calculator;
    // this->results.
    //TODO(tony) ya se llama este metodo en goldbachCalculator
    //calculator.calculateSums(numbers, results, sums);  // TODO(tony)cambiar los vectores por enteros.

    std::string title = "Goldbach Sums";

    httpResponse.body() << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1>" << title << "</h1>\n";
      this->serveGoldbachResponse(httpResponse, numbers, results, sums);
      httpResponse.body() << "  <hr><p><a href=\"/\">Back</a></p>\n"
      << "</html>\n";
  //} else {
    // Build the body for an invalid request
  //  this->printError(httpResponse);
  //}

  // Send the response to the client (user agent)
  return httpResponse.send();
}

#if 0
// TODO(tony) Este tranajo lo hace GoldbachAnalizer
bool GoldbachWebApp::serveGoldbachGetURI(HttpRequest& httpRequest
    , std::vector<int64_t> &numbers) {
  std::smatch matches;
  // cambiar las %C2 por , en el URI
  std::string uri;

  uri = httpRequest.getURI();
  this->replaceString(uri);
  std::regex inQuery("^/goldbach(/|\\?numbers=)([-?\\d+,?]*)$");
  if (std::regex_search(uri, matches, inQuery)) {
    assert(matches.length() >= 3);
    char del = ',';
    this->split(matches[2], del, numbers);
    return true;
  }
  return false;
}
#endif

void GoldbachWebApp::printError(HttpResponse& httpResponse) {
  std::string title = "Invalid request";
    httpResponse.body() << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1 class=\"err\">" << title << "</h1>\n"
      << "  <p>Invalid request for goldbach sum</p>\n"
      << "  <hr><p><a href=\"/\">Back</a></p>\n"
      << "</html>\n";
}

void GoldbachWebApp::split(std::string str, char del
    , std::vector<int64_t> &numbers) {
  std::string number;
  for (size_t number_char = 0; number_char < str.size(); ++number_char) {
    // if not found the delimitator, next number is concatenated to number.
    if (str[number_char] != del) {
      number += str[number_char];
    } else {  // the number is push towards numbers and clean the number.
      numbers.push_back(std::stoi(number));
      number = "";
    }
  }
  numbers.push_back(std::stoi(number));
}

void GoldbachWebApp::replaceString(std::string& uri) {
  for (size_t i = 0; i < uri.size(); ++i) {
    if (uri[i] == '%') {
      uri.replace(i, 3, ",");
    }
  }
}

// TODO(tony) cambiar  argumentos y for del metodo.
void GoldbachWebApp::serveGoldbachResponse(HttpResponse& httpResponse
    , std::vector<int64_t> numbers
    , std::vector<int64_t> results
    , std::vector<int64_t> sums) {
  int position = 0;
  for (size_t i = 0; i < numbers.size(); i++) {
    httpResponse.body() << "  <h2>" << numbers[i] << "</h2>\n";
    if (numbers[i] >= -5 && numbers[i] <= 5) {
      httpResponse.body()<< "  <p>" << "NA\n";
    }
    if (numbers[i] > 5) {
      httpResponse.body()<< "  <p>" << "Total Sums: " << sums[i] << "\n";
      if (numbers[i] %  2 == 0) {
        position += 2 * sums[i];
      } else {
        position += 3 * sums[i];
      }
    }
    if (numbers[i] < -5) {
      responseNegativeNumber(httpResponse, i, numbers, results, sums, position);
    }
  }
}

// TODO(tony) cambiar  argumentos y for del metodo.
void GoldbachWebApp::responseNegativeNumber(HttpResponse& httpResponse
    , size_t index
    , std::vector<int64_t> numbers
    , std::vector<int64_t> results
    , std::vector<int64_t> sums
    , int &position) {
  httpResponse.body()<< "  <p>" << "Total Sums: " << sums[index] << "\n";
  int numero = std::abs(numbers[index]);
  if (numero % 2 == 0) {
    for (int i = 0; i < sums[index]; i++) {
      httpResponse.body()<< "  <p>" << results[position]
      << " + " << results[position + 1];
      position += 2;
    }
  } else {
    for (int i = 0; i < sums[index]; i++) {
      httpResponse.body() << "  <p>" << results[position]
      << " + " << results[position + 1] << " + "
      << results[position + 2];
      position += 3;
    }
  }
}
