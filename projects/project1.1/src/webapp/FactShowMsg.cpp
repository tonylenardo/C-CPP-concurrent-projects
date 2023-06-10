#include "FactShowMsg.hpp"

FactShowMsg::FactShowMsg() {}

FactShowMsg::~FactShowMsg() {}

int FactShowMsg::run() {
  this->consumeForever();
  return EXIT_SUCCESS;
}

void FactShowMsg::consume(resPackage_t data) {
  this->serveGoldbachResponse(data);
}

void FactShowMsg::printError(resPackage_t& data) {
  std::string title = "Invalid request";
  data.response->body() << "<!DOCTYPE html>\n"
    << "<html lang=\"en\">\n"
    << "  <meta charset=\"ascii\"/>\n"
    << "  <title>" << title << "</title>\n"
    << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
    << "  <h1 class=\"err\">" << title << "</h1>\n"
    << "  <p>Invalid request for goldbach sum</p>\n"
    << "  <hr><p><a href=\"/goldbach\">Back</a></p>\n"
    << "</html>\n";
  delete data.response;
}

void FactShowMsg::serveGoldbachResponse(resPackage_t& data) {
  std::string title = "Prime Factorization";

  
  data.response->send();
  delete data.response;
}
