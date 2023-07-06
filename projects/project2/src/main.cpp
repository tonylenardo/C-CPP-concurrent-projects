// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include "Heatsim.hpp"

int main(int argc, char *argv[]) {
  int error = EXIT_SUCCESS;
  if (argc >= 2) {
    HeatSim obj;
    // Si se especificaron cantidad de hilos
    if (argc == 3) {
      obj.num_threads = std::stoi(argv[2]);
    }
    obj.run(argv);
  } else {
    throw std::runtime_error("Must provide a valid file name");
    error = EXIT_FAILURE;
  }
  return error;
}
