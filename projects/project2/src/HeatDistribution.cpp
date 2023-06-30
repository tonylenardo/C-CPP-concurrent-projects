// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#include <iostream>
#include <math.h>

#include "HeatDistribution.hpp"

HeatDistribution::HeatDistribution(data_t& data) {
  this->delta_time = data.delta_time;
  this->diffusion = data.diffusion;
  this->dimensions = data.dimensions;
  this->epsilon = data.epsilon;
  this->next_plate.resize(data.current_plate.size());
  for (size_t row = 0; row < this->next_plate.size(); ++row) {
    this->next_plate[row].resize(data.current_plate[row].size());
  }
}
HeatDistribution::~HeatDistribution() {}

int HeatDistribution::run(data_t& data) {
  int error = EXIT_SUCCESS;
  while(this->stateChange(data)) {}

  for (size_t row = 0; row < data.current_plate.size(); ++row) {
    for (size_t col = 0; col < data.current_plate[row].size(); ++col) {
      std::cout << this->next_plate[row][col] << " ";
    }
    std::cout << std::endl;
  }

  return error;
}

bool HeatDistribution::stateChange(data_t& data) {
  bool result = false;
  for (size_t row = 1; row < data.current_plate.size() - 1; ++row) {
    for (size_t col = 1; col < data.current_plate[row].size() - 1; ++col) {
      if (calculate_temperature(row, col, data) > this->epsilon) {
        result = true;
      }
    }
  }
  ++this->k;
  this->time_elapsed = this->delta_time * this->k;
  this->next_plate.swap(data.current_plate);
  return result;
}

double HeatDistribution::calculate_temperature(int row, int col, data_t& data) {
  this->next_plate[row][col] = data.current_plate[row][col] +
    ((this->delta_time * this->diffusion) / pow(this->dimensions, 2)) * (
      data.current_plate[row - 1][col]
    + data.current_plate[row][col + 1]
    + data.current_plate[row][col - 1]
    + data.current_plate[row + 1][col] 
    - 4 * data.current_plate[row][col]);
  std::cout << this->next_plate[row][col] << std::endl;
  return std::abs(this->next_plate[row][col] - data.current_plate[row][col]);
}
