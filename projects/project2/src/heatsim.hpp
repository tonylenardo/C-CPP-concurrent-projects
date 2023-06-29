// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include <iostream>
#include <string.h>
#include <vector>

typedef struct data {
  std::string plate;
  float delta_time;
  float difusion;
  float dimensions;
  float sensibility;
} data_t;

class heatsim {
 private:
  std::vector<std::string> info;
  std::vector<data_t> jobs;
  std::string path;
 public:
  heatsim(){};
  void run(char *argv[]);
  void analyze_arguments(char *argv[]);
  void extract_data();
  ~heatsim(){};
};
