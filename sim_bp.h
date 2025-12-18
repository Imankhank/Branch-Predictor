#ifndef SIM_BP_H
#define SIM_BP_H
#include <vector>

typedef struct bp_params{
    unsigned long int K;
    unsigned long int M1;
    unsigned long int M2;
    unsigned long int N;
    char*             bp_name;
}bp_params;

struct BimodalColumns {
    int PREDICTOR_COUNTER;  
};
struct PredictorTable {
    std::vector<BimodalColumns> ROWS;
};
struct branchPredictorStats {
    unsigned long NUMBER_OF_PREDICTIONS = 0;
    unsigned long NUMBER_OF_MISPREDICTIONS = 0;
};

#endif
