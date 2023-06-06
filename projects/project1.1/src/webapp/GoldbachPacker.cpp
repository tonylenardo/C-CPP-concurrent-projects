// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include "GoldbachPacker.hpp"

GoldbachPacker::GoldbachPacker() {}

GoldbachPacker::~GoldbachPacker() {}

int GoldbachPacker::run() {
  int counter = 0;
  while (counter < 3) {
    this->consumeForever();
    counter++;
  }
  //this->produce(); // mandar condicion de parada 
  return EXIT_SUCCESS;
}

void GoldbachPacker::consume(reqProcessed_t data) {
  int64_t cont = 0; // class member?
  package.resize(data.totalNumbers);
  std::vector<reqProcessed_t> package; package.insert(data, data.pos);

  this->packages.pushback(package);

  while (this->cont[data.id] < data.totalNumbers) {
    // wait to complete package
  }
}
