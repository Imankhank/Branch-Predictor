#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sim_bp.h"
#include <stdint.h>
#include <string>
using namespace std;
uint32_t extract_lower_bits(uint32_t addr, int k)
{
    uint32_t shifted_num = addr >> 2;
    uint32_t mask = (1U << k) - 1;
    return shifted_num & mask;
}
unsigned int extract_upper_bits(unsigned long value, int total_bits, int K)
{
    return value >> (total_bits - K);
}

void print_bits(uint32_t value, int bits)
{
    for (int i = bits - 1; i >= 0; i--)
        printf("%d", (value >> i) & 1);
}
// TRACE TABLE =========================================================
void PredictorTableFn(PredictorTable &table, char outcome, uint32_t TABLE_INDEX_BITS, branchPredictorStats &stats, const std::string &predictorType)
{
    for (size_t i = 0; i < table.ROWS.size(); i++)
    {
        if (i == TABLE_INDEX_BITS)
        {
            if (outcome == 'n')
            {
                if (table.ROWS[i].PREDICTOR_COUNTER >= 2 && predictorType != "hybrid")
                    stats.NUMBER_OF_MISPREDICTIONS++;

                if (table.ROWS[i].PREDICTOR_COUNTER > 0)
                    table.ROWS[i].PREDICTOR_COUNTER--;
            }
            else
            {
                if (table.ROWS[i].PREDICTOR_COUNTER <= 1 && predictorType != "hybrid")
                    stats.NUMBER_OF_MISPREDICTIONS++;

                if (table.ROWS[i].PREDICTOR_COUNTER < 3)
                    table.ROWS[i].PREDICTOR_COUNTER++;
            }

            break;
        }
    }
}

int main(int argc, char *argv[])
{
    FILE *FP;               // File handler
    char *trace_file;       // Variable that holds trace file name;
    bp_params params;       // look at sim_bp.h header file for the the definition of struct bp_params
    char outcome;           // Variable holds branch outcome
    unsigned long int addr; // Variable holds the address read from input file
    // PredictorTable PredictorTable;
    PredictorTable BimodalTable;
    PredictorTable GshareTable;
    PredictorTable hybridTable;
    branchPredictorStats STATS;

    if (!(argc == 4 || argc == 5 || argc == 7))
    {
        printf("Error: Wrong number of inputs:%d\n", argc - 1);
        exit(EXIT_FAILURE);
    }
    params.bp_name = argv[1];
    // TABLE CREATION BIMODAL ==============================================
    if (strcmp(params.bp_name, "bimodal") == 0)
    {
        if (argc != 4)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.M2 = strtoul(argv[2], NULL, 10);
        trace_file = argv[3];
        printf("COMMAND\n %s %s %lu %s\n", argv[0], params.bp_name, params.M2, trace_file);
        int TOTAL_ROWS = 1 << params.M2;

        BimodalTable.ROWS.resize(TOTAL_ROWS);
        for (auto &ROW : BimodalTable.ROWS)
        {
            ROW.PREDICTOR_COUNTER = 2;
        }
    }
    // TABLE CREATION GSHARE ==============================================
    else if (strcmp(params.bp_name, "gshare") == 0) // Gshare
    {
        if (argc != 5)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.M1 = strtoul(argv[2], NULL, 10);
        params.N = strtoul(argv[3], NULL, 10);
        trace_file = argv[4];
        printf("COMMAND\n %s %s %lu %lu %s\n", argv[0], params.bp_name, params.M1, params.N, trace_file);
        int TOTAL_ROWS = 1 << params.M1;
        GshareTable.ROWS.resize(TOTAL_ROWS);
        for (auto &ROW : GshareTable.ROWS)
        {
            ROW.PREDICTOR_COUNTER = 2;
        }
    }
    // TABLE CREATION HYBRID ==============================================
    else if (strcmp(params.bp_name, "hybrid") == 0)
    {
        if (argc != 7)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.K = strtoul(argv[2], NULL, 10);
        params.M1 = strtoul(argv[3], NULL, 10);
        params.N = strtoul(argv[4], NULL, 10);
        params.M2 = strtoul(argv[5], NULL, 10);
        trace_file = argv[6];
        printf("COMMAND\n %s %s %lu %lu %lu %lu %s\n", argv[0], params.bp_name, params.K, params.M1, params.N, params.M2, trace_file);
        int BIMODAL_TOTAL_ROWS = 1 << params.M2;
        BimodalTable.ROWS.resize(BIMODAL_TOTAL_ROWS);
        for (auto &ROW : BimodalTable.ROWS)
        {
            ROW.PREDICTOR_COUNTER = 2;
        }
        int GSHARE_TOTAL_ROWS = 1 << params.M1;
        GshareTable.ROWS.resize(GSHARE_TOTAL_ROWS);
        for (auto &ROW : GshareTable.ROWS)
        {
            ROW.PREDICTOR_COUNTER = 2;
        }
        int HYBRID_TOTAL_ROWS = 1 << params.K;
        hybridTable.ROWS.resize(HYBRID_TOTAL_ROWS);
        for (auto &ROW : hybridTable.ROWS)
        {
            ROW.PREDICTOR_COUNTER = 1;
        }
    }
    else
    {
        printf("Error: Wrong branch predictor name:%s\n", params.bp_name);
        exit(EXIT_FAILURE);
    }
    // Open trace_file in read mode
    FP = fopen(trace_file, "r");
    if (FP == NULL)
    {
        printf("Error: Unable to open file %s\n", trace_file);
        exit(EXIT_FAILURE);
    }

    char str[2];
    uint32_t GHR = 0;

    while (fscanf(FP, "%lx %s", &addr, str) != EOF)
    {
        STATS.NUMBER_OF_PREDICTIONS++;
        outcome = str[0];
        if (strcmp(params.bp_name, "bimodal") == 0)
        {
            if (argc != 4)
            {
                printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
                exit(EXIT_FAILURE);
            }
            uint32_t TABLE_INDEX_BITS = extract_lower_bits(addr, params.M2);
            PredictorTableFn(BimodalTable, outcome, TABLE_INDEX_BITS, STATS, "bimodal");
        }
        if (strcmp(params.bp_name, "gshare") == 0)
        {
            if (argc != 5)
            {
                printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
                exit(EXIT_FAILURE);
            }

            if (params.N == 0)
            {
                uint32_t TABLE_INDEX_BITS = extract_lower_bits(addr, params.M1);
                PredictorTableFn(GshareTable, outcome, TABLE_INDEX_BITS, STATS, "bimodal");
            }
            else
            {
                uint32_t ADDRESS_LOWER_BITS = extract_lower_bits(addr, params.M1);
                uint32_t LOWER_BITS = ADDRESS_LOWER_BITS & ((1U << (params.M1 - params.N)) - 1);
                uint32_t UPPER_BITS = extract_upper_bits(ADDRESS_LOWER_BITS, params.M1, params.N);
                uint32_t UPPER_BITS_XOR_GSHARE_BITS = UPPER_BITS ^ GHR;
                uint32_t TABLE_INDEX_BITS = (UPPER_BITS_XOR_GSHARE_BITS << (params.M1 - params.N)) | LOWER_BITS;
                PredictorTableFn(GshareTable, outcome, TABLE_INDEX_BITS, STATS, "gshare");
                GHR = (GHR >> 1) | ((outcome == 't' ? 1 : 0) << (params.N - 1));
            }
        }
        else if (strcmp(params.bp_name, "hybrid") == 0)
        {
            if (argc != 7)
            {
                printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
                exit(EXIT_FAILURE);
            }
            // =========================BIMODAL AND HYBRID================================
            uint32_t BIMODAL_INDEX = extract_lower_bits(addr, params.M2);
            uint32_t HYBRID_INDEX = extract_lower_bits(addr, params.K);
            // =========================BIMODAL================================

            // =========================GSHARE================================
            int32_t ADDRESS_LOWER_BITS = extract_lower_bits(addr, params.M1);
            uint32_t LOWER_BITS = ADDRESS_LOWER_BITS & ((1U << (params.M1 - params.N)) - 1);
            uint32_t UPPER_BITS = extract_upper_bits(ADDRESS_LOWER_BITS, params.M1, params.N);
            uint32_t UPPER_BITS_XOR_GSHARE_BITS = UPPER_BITS ^ GHR;
            uint32_t GSHARE_INDEX = (UPPER_BITS_XOR_GSHARE_BITS << (params.M1 - params.N)) | LOWER_BITS;
            // =========================GSHARE================================
            bool BIMODAL_PREDICTION = BimodalTable.ROWS[BIMODAL_INDEX].PREDICTOR_COUNTER >= 2 ? true : false;
            bool GSHARE_PREDICTION = GshareTable.ROWS[GSHARE_INDEX].PREDICTOR_COUNTER >= 2 ? true : false;
            bool PREDICTION_FROM_TRACE = outcome == 't' ? true : false;
            int HYBRID_COUNTER_VALUE = hybridTable.ROWS[HYBRID_INDEX].PREDICTOR_COUNTER;
            if (PREDICTION_FROM_TRACE != (HYBRID_COUNTER_VALUE >= 2 ? GSHARE_PREDICTION : BIMODAL_PREDICTION))
            {
                STATS.NUMBER_OF_MISPREDICTIONS++;
            }
            if (hybridTable.ROWS[HYBRID_INDEX].PREDICTOR_COUNTER >= 2)
            {
                PredictorTableFn(GshareTable, outcome, GSHARE_INDEX, STATS, "hybrid");
            }
            else
            {
                PredictorTableFn(BimodalTable, outcome, BIMODAL_INDEX, STATS, "hybrid");
            }

            for (size_t i = 0; i < hybridTable.ROWS.size(); i++)
            {
                if (i == HYBRID_INDEX)
                {
                    if (hybridTable.ROWS[HYBRID_INDEX].PREDICTOR_COUNTER > 0 && PREDICTION_FROM_TRACE == BIMODAL_PREDICTION && PREDICTION_FROM_TRACE != GSHARE_PREDICTION)
                    {
                        hybridTable.ROWS[HYBRID_INDEX].PREDICTOR_COUNTER--;
                    }
                    else if (hybridTable.ROWS[HYBRID_INDEX].PREDICTOR_COUNTER < 3 && PREDICTION_FROM_TRACE != BIMODAL_PREDICTION && PREDICTION_FROM_TRACE == GSHARE_PREDICTION)
                    {
                        hybridTable.ROWS[HYBRID_INDEX].PREDICTOR_COUNTER++;
                    }

                    break;
                }
            }
            GHR = (GHR >> 1) | ((outcome == 't' ? 1 : 0) << (params.N - 1));
        }
    }
    printf("OUTPUT\n");
    printf(" number of predictions:    %lu\n", STATS.NUMBER_OF_PREDICTIONS);
    printf(" number of mispredictions: %lu\n", STATS.NUMBER_OF_MISPREDICTIONS);
    double misprediction_rate = 100.0 * STATS.NUMBER_OF_MISPREDICTIONS / STATS.NUMBER_OF_PREDICTIONS;
    printf(" misprediction rate:       %.2f%%\n", misprediction_rate);

    if (strcmp(params.bp_name, "bimodal") == 0)
    {
        printf("FINAL BIMODAL CONTENTS\n");
        for (size_t i = 0; i < BimodalTable.ROWS.size(); i++)
            printf(" %zu\t%d\n", i, BimodalTable.ROWS[i].PREDICTOR_COUNTER);
    }
    else if (strcmp(params.bp_name, "gshare") == 0)
    {
        printf("FINAL GSHARE CONTENTS\n");
        for (size_t i = 0; i < GshareTable.ROWS.size(); i++)
            printf(" %zu\t%d\n", i, GshareTable.ROWS[i].PREDICTOR_COUNTER);
    }
    else if (strcmp(params.bp_name, "hybrid") == 0)
    {
        printf("FINAL CHOOSER CONTENTS\n");
        for (size_t i = 0; i < hybridTable.ROWS.size(); i++)
            printf(" %zu\t%d\n", i, hybridTable.ROWS[i].PREDICTOR_COUNTER);
        printf("FINAL GSHARE CONTENTS\n");
        for (size_t i = 0; i < GshareTable.ROWS.size(); i++)
            printf(" %zu\t%d\n", i, GshareTable.ROWS[i].PREDICTOR_COUNTER);
        printf("FINAL BIMODAL CONTENTS\n");
        for (size_t i = 0; i < BimodalTable.ROWS.size(); i++)
            printf(" %zu\t%d\n", i, BimodalTable.ROWS[i].PREDICTOR_COUNTER);
    }
    return 0;
}