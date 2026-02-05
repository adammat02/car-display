#include "queue.h"
#include <stdbool.h>

void Queue_Init(Queue *q) {
  q->begin = 0;
  q->end = 0;
  q->size = 0;
  memset(q->messages, 0, sizeof(q->messages));
}

const bool Queue_IsEmpty(Queue *q){
  return q->size == 0;
}

bool Enque(Queue *q, const char *message) {
  if (q->size < QUEUE_SIZE) {
    strcpy(q->messages[q->end], message);
    q->end = (q->end + 1) % QUEUE_SIZE;
    q->size++;
    return true;
  } else {
    return false;
  }
}

bool Deque(Queue *q, char *message)
{
  if (q->size > 0)
  {
    strcpy(message, q->messages[q->begin]);
    memset(&q->messages[q->begin], 0, MAX_MESSAGE_SIZE);
    q->begin = (q->begin + 1) % QUEUE_SIZE;
    q->size--;
    return true;
  }
  else
  {
    return false;
  }
}