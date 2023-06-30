// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include <fstream>
#include <sstream>
#include <string>
#include "HeatSim.hpp"
#include "HeatDistribution.hpp"

void HeatSim::run(char *argv[]) {
  analyze_arguments(argv);
  extract_data();
  fill_matrix();
}

void HeatSim::analyze_arguments(char *argv[]) {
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
    this->jobs.resize(this->info.size());
  } else {
   throw std::runtime_error("Couldn't open file");
  }
}

void HeatSim::extract_data() {
  for (size_t i = 0; i < this->info.size(); i++) {
    std::string aux = "";
    std::vector<std::string> tmp;
    for (size_t j = 0; j < this->info[i].size(); j++) {
      if (this->info[i][j] != ' ') {
        aux = aux + this->info[i][j];
        if (j == this->info[i].size() - 1) {
          tmp.push_back(aux);
        }
      } else {
        if (aux != "") {
          tmp.push_back(aux);
        }
        aux = "";
      }
    }
    for (size_t k = 0; k < tmp.size(); k++) {
      std::string tmp_path;
      switch (k) {
      case 0:
        tmp_path = this->path + tmp[k];
        this->jobs[i].plate_name = tmp_path;
        break;
      case 1:
        this->jobs[i].delta_time = std::stof(tmp[k]);
        break;
      case 2:
        this->jobs[i].diffusion = std::stof(tmp[k]);
        break;
      case 3:
        this->jobs[i].dimensions = std::stof(tmp[k]);
        break;
      case 4:
        this->jobs[i].epsilon = std::stof(tmp[k]);
        break;
      default:
        break;
      }      
    }
  }
}

void HeatSim::fill_matrix() {
  // itera sobre todas las placas
  for (size_t i = 0; i < this->jobs.size(); i++) {
    std::ifstream file(this->jobs[i].plate_name, std::ios::binary);
    if (!file.is_open()) {
      throw std::runtime_error("Couldn't open file");
    }
    size_t rows, cols;
    file.read((char*)&rows, 8);
    file.read((char*)&cols, 8);
    double number = 0.0;
    this->jobs[i].current_plate.resize(rows);
    for (size_t row = 0; row < rows; row++) {
      this->jobs[i].current_plate[row].resize(cols);
      for (size_t col = 0; col < cols; col++) {
        number = 0.0;
        file.read((char*)&number, 8);
        this->jobs[i].current_plate[row][col] = number;
      }
    }
    file.close();
    HeatDistribution heatDistribution(this->jobs[i]);
    heatDistribution.run(this->jobs[i]);
  }
}
