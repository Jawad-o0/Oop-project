#include "Controllers/MemberController.h"
#include "Controllers/TrainerController.h"

int main() {
    MemberController controller;
    controller.run();

    TrainerController trainerController;
    trainerController.run();
    return 0;
}
