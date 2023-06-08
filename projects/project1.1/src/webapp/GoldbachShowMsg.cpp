// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include "GoldbachShowMsg.hpp"

GoldbachShowMsg::GoldbachShowMsg() {}

GoldbachShowMsg::~GoldbachShowMsg() {}

int GoldbachShowMsg::run() {
  this->consumeForever();
  return EXIT_SUCCESS;
}

void GoldbachShowMsg::consume(resPackage_t data) {
  // desmenusar struct
}

void GoldbachShowMsg::printError(HttpResponse& httpResponse) {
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

// TODO(tony) cambiar  argumentos y for del metodo.
void GoldbachShowMsg::serveGoldbachResponse(HttpResponse& httpResponse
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
void GoldbachShowMsg::responseNegativeNumber(HttpResponse& httpResponse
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
