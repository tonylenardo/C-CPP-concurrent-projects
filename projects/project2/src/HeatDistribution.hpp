// Copyright 2023 Adrián Rivas <adrian.rivas@ucr.ac.cr>
// Copyright 2023 Dario Murillo <dario.murillo@ucr.ac.cr>
// Copyright 2023 Antony Picado <antony.picado@ucr.ac.cr>
// Copyright 2023 Sebastian Venegas <sebastian.venegas@ucr.ac.cr>

#ifndef HEADDISTRIBUTION_HH
#define HEADDISTRIBUTION_HH

#include "common.hpp"

#include "stdio.h"
#include <vector>

class HeatDistribution {
private:
  float delta_time;
  float diffusion;
  float dimensions;
  float epsilon;
  float time_elapsed;
  float k;
  std::vector <std::vector<double> > next_plate;
  std::vector <std::vector<double> > temp_plate;

  /**
   * @brief Calculate the temperature and update the cell.
   * 
   * @param row current row
   * @param col current col
   * @param data 
   * @return return the absolute value of the change of temperature.
   */
  double calculate_temperature(int row, int col, data_t& data);
  bool stateChange(data_t& data);
public:
  HeatDistribution(data_t &data);
  int run(data_t &data);
  ~HeatDistribution();
};
#endif  // HEADDISTRIBUTION_HH
