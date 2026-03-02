#include "ardu.h"


int map(int val, int I_Min, int I_Max, int O_Min, int O_Max)
{
  return (val - I_Min) * (O_Max - O_Min) / (I_Max - I_Min) + O_Min;
}

