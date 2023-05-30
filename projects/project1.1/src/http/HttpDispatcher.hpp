// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef HTTPDISPATCHER_HPP
#define HTTPDISPATCHER_HPP

#include <string>
#include <vector>

#include "Dispatcher.hpp"

#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "HttpConnectionHandler.hpp"

class HttpDispatcher : public Dispatcher<int, reqRes_t> {
  DISABLE_COPY(HttpDispatcher);

 protected:
  /// Array of web applications
  std::vector<HttpApp*> applications;

 public:
  explicit HttpDispatcher(std::vector<HttpApp*> applications) {
    this->applications = applications;
  }
  ~HttpDispatcher();
  int run() override;

  int extractKey(const reqRes_t& data) const override;
  /// Route, that provide an answer according to the URI value
  /// For example, home page is handled different than a number
  int route(reqRes_t& httpData);
  /// Sends a page for a non found resouce in this server. This method is called
  /// if none of the registered web applications handled the request.
  /// If you want to override this method, create a web app, e.g NotFoundWebApp
  /// that reacts to all URIs, and chain it as the last web app
  bool serveNotFound(HttpRequest& httpRequest, HttpResponse& httpResponse);
};

#endif  // HTTPDISPATCHER_HPP