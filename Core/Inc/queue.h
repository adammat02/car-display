#ifndef QUEUE_H
#define QUEUE_H

#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define QUEUE_SIZE 10
#define MAX_MESSAGE_SIZE 100

typedef struct
{
  char messages[QUEUE_SIZE][MAX_MESSAGE_SIZE];
  uint16_t begin;
  uint16_t end;
  uint16_t size;

} Queue;

void Queue_Init(Queue *q);
const bool Queue_IsEmpty(Queue *q);
bool Deque(Queue *q, char *message);
bool Enque(Queue *q, const char *message);

#endif /* QUEUE_H */