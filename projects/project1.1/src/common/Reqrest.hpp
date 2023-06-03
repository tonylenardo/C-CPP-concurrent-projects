// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef REQREST_HPP
#define REQREST_HPP

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

/**
 * 
 * @struct reqRes_t
 * @brief Struct that stores the requests and responses.
*/
typedef struct reqRes {
  /// @brief request
  HttpRequest* httpRequest;
  /// @brief response
  HttpResponse* httpResponse;

  public:
    /// @brief default constructor sets pointers in null
    reqRes(HttpRequest* request = nullptr, HttpResponse* response = nullptr):
    httpRequest(request), httpResponse(response){};
    /// @brief operator overload to check stop condition
    inline bool operator==(const reqRes& other) const {
    return this->httpRequest == other.httpRequest
      && this->httpResponse == other.httpResponse;
  }
} reqRes_t;



#endif // REQREST_HPP