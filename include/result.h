#ifndef RESULT_H
#define RESULT_H

typedef enum {
    T,
    E,
} Type;

typedef struct {
    Type type;
    void *value;
    short len;
} Result;

#endif
