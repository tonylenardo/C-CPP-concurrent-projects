// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include "GoldReqAnalizer.hpp"

GoldReqAnalizer::GoldReqAnalizer() {}

GoldReqAnalizer::~GoldReqAnalizer() {}

int GoldReqAnalizer::run() {
  this->consumeForever();
  // stop condition
  return EXIT_SUCCESS;
}

void GoldReqAnalizer::consume(reqRes_t data) {
  std::vector<int64_t> numbers;
  std::smatch matches;
  // cambiar las %C2 por , en el URI
  std::string uri;

  uri = data.httpRequest->getURI();
  this->replaceString(uri);
  std::regex inQuery("^/goldbach(/|\\?numbers=)([-?\\d+,?]*)$");
  std::regex_search(uri, matches, inQuery);
  assert(matches.length() >= 3);
  char del = ',';
  this->split(matches[2], del, numbers);

  for (int64_t i = 0; i < (int64_t)numbers.size(); i++) {
    reqProcessed* datos = new reqProcessed();
    datos->pos = i;
    datos->number = numbers[i];
    datos->response = data.httpResponse;
    datos->totalNumbers = numbers.size();
    datos->id = this->cont;
    this->produce(datos);
  }
}

void GoldReqAnalizer::split(std::string str, char del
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

void GoldReqAnalizer::replaceString(std::string& uri) {
  for (size_t i = 0; i < uri.size(); ++i) {
    if (uri[i] == '%') {
      uri.replace(i, 3, ",");
    }
  }
}
