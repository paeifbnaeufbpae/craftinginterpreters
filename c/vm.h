#ifndef clox_vm_h
#define clox_vm_h

#include "object.h"
#include "chunk.h"
#include "table.h"
#include "value.h"

#define FRAMES_MAX 64
#define STACK_MAX (FRAMES_MAX * UINT8_COUNT)

// represents a single ongoing function call
typedef struct {
  // the function being called
  ObjClosure *closure;

  // our instruction pointer
  uint8_t *ip;

  // points into the vm's value stack (the first slot we can use)
  Value *slots;
} CallFrame;

typedef struct {
  CallFrame frames[FRAMES_MAX];
  int frameCount;

  // the value stack
  Value stack[STACK_MAX];
  Value *stackTop; // exclusive (one after the last element)

  // global variable table
  Table globals;

  // interned strings (hash set)
  Table strings;

  ObjString *initString; // literally the string "init"

  ObjUpvalue *openUpvalues;

  size_t bytesAllocated;
  size_t nextGC; // threshold

  // intrusive linked list of objects
  Obj *objects;

  // gc
  int grayCount;
  int grayCapacity;
  Obj **grayStack;
} VM;

typedef enum {
  INTERPRET_OK,
  INTERPRET_COMPILE_ERROR,
  INTERPRET_RUNTIME_ERROR
} InterpretResult;

extern VM vm;

void initVM();
void freeVM();

InterpretResult interpret(const char *source);

void push(Value value);
Value pop();

#endif