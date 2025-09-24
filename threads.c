#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Функция для потока — имитация работы "клиента"
void* client_thread(void* arg) {
    int client_id = *(int*)arg;  // получаем ID клиента
    printf("Клиент %d подключился\n", client_id);
    sleep(2);  // имитация обработки
    printf("Клиент %d завершил работу\n", client_id);

    // Возвращаем сообщение (как void*)
    char* result = "OK";
    return result;
}

int main() {
    pthread_t thread;
    void* thread_result;   // сюда pthread_join запишет результат
    int client_id = 1;

    // Создаем поток
    if (pthread_create(&thread, NULL, client_thread, &client_id) != 0) {
        perror("pthread_create");
        exit(1);
    }

    // Ждем завершения потока и получаем его результат
    if (pthread_join(thread, &thread_result) != 0) {
        perror("pthread_join");
        exit(1);
    }

    // Выводим результат
    printf("Поток вернул: %s\n", (char*)thread_result);

    return 0;
}
