#include <mt/mt_prng.h>
#include <so/so_array.h>
#include <so/so_utility_lot_service.h>
#include <types.h>

bool soUtilityLotService::lotSimple(int percent) {
    if (percent < 0) {
        return false;
    }
    return randi(percent) == 0;
}

bool soUtilityLotService::lotRate(float rate) {
    if (rate < 0.0f) {
        return false;
    }
    if (rate >= 1.0f) {
        return true;
    }
    return randf() < rate;
}

int soUtilityLotService::lotTable(soArray<float>* weightsArray) {
    const soArray<float>* weights = weightsArray;
    float total = 0.0f;
    for (int i = 0; i < weights->size(); i++) {
        total += weights->at(i);
    }
    if (total <= 0.0f) {
        return -1;
    }
    float roll = total * randf();
    float sum = 0.0f;
    if (sum == roll) {
        for (int i = 0; i < weights->size(); i++) {
            if (weights->at(i) >= sum) {
                return i;
            }
        }
        return -1;
    }
    for (int i = 0; i < weights->size(); i++) {
        sum += weights->at(i);
        if (roll <= sum) {
            return i;
        }
    }
    return -1;
}
