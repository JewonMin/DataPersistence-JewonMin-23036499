#pragma once
#include "../repository/JsonRepository.h"

class AppController {
public:
    explicit AppController(JsonRepository& repo);
    void run();

private:
    void showMenu()      const;
    void handleList();
    void handleRead();
    void handleCreate();
    void handleUpdate();
    void handleDelete();

    JsonRepository& m_repo;
};
