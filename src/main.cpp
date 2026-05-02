#include <stdio.h>
#include <assert.h>
#include <SFML/Graphics.hpp>

#include "visual.h"
#include "output.h"

int main() {
    WriteMeasuredTime("data/output1_O3.txt", PrintSet);
    WriteMeasuredTime("data/output2_O3.txt", PrintSetLoopUnroll);
    WriteMeasuredTime("data/output3_O3.txt", PrintSetVector);
}