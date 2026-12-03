#include "distortion.h"

Distortion::Distortion(int d) : drive(d) {}

void Distortion::setDrive(int d) noexcept {
    drive = (d >= 0 ? d : 0);
}