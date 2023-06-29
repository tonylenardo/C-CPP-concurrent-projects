// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include "heatsim.hpp"

int main(int argc, char *argv[]) {
  if (argc == 2) {
    heatsim obj;
    obj.run(argv);   
  } else {
    std::cerr << "Invalid parameters" << std::endl;
  }
  return 0;
}
