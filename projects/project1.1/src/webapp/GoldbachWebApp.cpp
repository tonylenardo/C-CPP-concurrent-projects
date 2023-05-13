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
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "GoldbachCalculator.hpp"

GoldbachWebApp::GoldbachWebApp() {
}

GoldbachWebApp::~GoldbachWebApp() {
}

void GoldbachWebApp::start() {
  // TODO(you): Start producers, consumers, assemblers...
}

void GoldbachWebApp::stop() {
  // TODO(you): Stop producers, consumers, assemblers...
}

bool GoldbachWebApp::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  // If the home page was asked
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/") {
    return this->serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "goldbach/" is for this web app
  if (httpRequest.getURI().rfind("/goldbach", 0) == 0) {
    return this->serveGoldbach(httpRequest, httpResponse);
  }

  // Unrecognized request
  return false;
}

// TODO(you): Fix code redundancy in the following methods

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
  return httpResponse.send();
}

bool GoldbachWebApp::serveGoldbach(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void)httpRequest;

  // Set HTTP response metadata (headers)
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  if (this->serveGoldbachGetURI(httpRequest)) {
    GoldbachCalculator calculator;
    // this->results.
    calculator.calculateSums(this->numbers, this->results, this->sums);

    // TODO(you): Factorization must not be done by factorization threads
    // Build the body of the response
    std::string title = "Goldbach Sums of " + std::to_string(this->numbers[0]);
    httpResponse.body() << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1>" << title << "</h1>\n"

      << "  <hr><p><a href=\"/\">Back</a></p>\n"
      << "</html>\n";
  } else {
    // Build the body for an invalid request
    this->printError(httpResponse);
  }

  // Send the response to the client (user agent)
  return httpResponse.send();
}

bool GoldbachWebApp::serveGoldbachGetURI(HttpRequest& httpRequest) {
  // If a number was asked in the form "/fact/1223"
  // or "/fact?number=1223"
  // TODO(you): URI can be a multi-value list, e.g: 100,2784,-53,200771728
  // TODO(you): Use arbitrary precision for numbers larger than int64_t
  // TODO(you): Modularize this method
  std::smatch matches;
  this->numbers.clear();
  this->results.clear();
  this->sums.clear();
  // cambiar las %C2 por , en el URI
  std::string uri;
  

  uri = httpRequest.getURI();
  this->replaceString(uri);
  std::regex inQuery("^/goldbach(/|\\?numbers=)([-?\\d+,?]*)$");
  if (std::regex_search(uri, matches, inQuery)) {
    assert(matches.length() >= 3);
    char del = ',';
    this->split(matches[2], del);
    // this->numbers.push_back(std::stoll(matches[2]));
    return true;
  }
  return false;
}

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

void GoldbachWebApp::split(std::string str, char del) {
	std::string number;
	for (size_t number_char = 0; number_char < str.size(); ++number_char) {
    // if not found the delimitator, next number is concatenated to number.
		if (str[number_char] != del) {
			number += str[number_char];
		}
		else { // the number is push towards numbers and clean the number.
			this->numbers.push_back(std::stoi(number));
			number = "";
		}
	}
  
	this->numbers.push_back(std::stoi(number));
  std::cout << this->numbers.back() << std::endl;
}

void GoldbachWebApp::replaceString(std::string& uri) {
  for (size_t i = 0; i < uri.size(); ++i) {
    if (uri[i] == '%') {
      uri.replace(i,3, ",");
    }
  }
}

void GoldbachWebApp::serveGoldbachResponse() {
  for (size_t i = 0; i < this->numbers.size(); i++) {
    << "  <h2>" << this->numbers[i] << "</h2>\n"
    if (this->numbers[i] > 0 && this->numbers[i] < 5) {
      << "  <p>" << "NA\n"
    }
    if (this->numbers[i] > 5) {
      << "  <p>" << "Total Sums: " << this->sums[i] << "\n"
    }
    if (this->numbers[i] < 0) {
      responseNegativeNumber(i);
    }
  }
}

void GoldbachWebApp::responseNegativeNumber(size_t i) {
  if(this->numbers[i] % 2) {
    << "  <p>" << this->numbers[i] << " = " << this->sums[i] << " : "
    for (this->position; this->position < this->sums[i]; this->position += 2) {
      if (this->position == sums[i]-1) {
        << "  <p>" << results[position] << " + " << results[position + 1]
      } else {
        << "  <p>" << results[position] << " + " << results[position + 1] << ", "
      }
    }
  } else {
    for (this->position; this->position < this->sums[i]; this->position += 3) {
      if (this->position == sums[i]-1) {
        << "  <p>" << results[position] << " + " << results[position + 1] << " + "
        << results[position + 2]
      } else {
        << "  <p>" << results[position] << " + " << results[position + 1] << " + "
        << results[position + 2] << ", "
      }
    }
  }
}