#include "repository/JsonRepository.h"
#include "controller/AppController.h"

int main() {
    JsonRepository repo("data/items.json");
    AppController  controller(repo);
    controller.run();
    return 0;
}
