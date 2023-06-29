// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include <fstream>
#include "heatsim.hpp"

void heatsim::run(char *argv[]) {
  analyze_arguments(argv);
  extract_data();
}

void heatsim::analyze_arguments(char *argv[]) {
  std::string job = argv[1];
  this->path = job.substr(0, job.find_last_of("/") + 1);
  std::string input;
  std::ifstream file;
  file.open(job, std::ifstream::in);
  if (file.is_open()) {
    while (std::getline(file, input)) {
      this->info.push_back(input);
    }
    file.close();
  } else {
    std::cerr << "Couldn't open file" << std::endl;
  }
}

void heatsim::extract_data() {
  int cont = 0;
  for (size_t i = 0; i < this->info.size(); i++) {
    for (size_t j = 0; j < this->info[i].size(); j++) {
      std::string aux = "";
      if (this->info[i][j] != ' ') {
        aux += this->info[i][j];
      } else {
        if (cont == 0) {
          this->jobs[i].plate = this->path + aux;
        } else if (cont == 1) {
          this->jobs[i].delta_time = std::stof(aux);
          std::cout << this->jobs[i].delta_time << std::endl;
        } else if (cont == 3) {
          this->jobs[i].difusion = std::stof(aux);
        } else if (cont == 4) {
          this->jobs[i].dimensions = std::stof(aux);
        } else {
          this->jobs[i].sensibility = std::stof(aux);
        }
        aux = "";
        ++cont;
      }
    }
    cont = 0;
  }
}

