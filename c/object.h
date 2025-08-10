#ifndef clox_object_h
#define clox_object_h

#include "common.h"
#include "chunk.h"
#include "value.h"

// assume a value is an object and get its type
#define OBJ_TYPE(value) (AS_OBJ(value)->type)

// is the value a string object?
#define IS_STRING(value) isObjType(value, OBJ_STRING)

// is the value a function object?
#define IS_FUNCTION(value) isObjType(value, OBJ_FUNCTION)

// is the value a native function object?
#define IS_NATIVE(value) isObjType(value, OBJ_NATIVE)

// assume a value is a string object
#define AS_STRING(value) ((ObjString *)AS_OBJ(value))

// assume a value is a function object
#define AS_FUNCTION(value) ((ObjFunction *)AS_OBJ(value))

// assume a value is a native function object
#define AS_NATIVE(value) (((ObjNative *)AS_OBJ(value))->function)

// assume a value is a string object and then access its char array
#define AS_CSTRING(value) (((ObjString *)AS_OBJ(value))->chars)

typedef enum {
  OBJ_FUNCTION,
  OBJ_NATIVE,
  OBJ_STRING,
} ObjType;

struct Obj {
  ObjType type;

  // next in line in the list of objects that the vm stores
  struct Obj *next;
};

typedef struct {
  Obj obj;

  int arity;

  // we own this chunk
  Chunk chunk;

  // managed by garbage collector
  ObjString *name;
} ObjFunction;

typedef Value (*NativeFn)(int argCount, Value *args);

typedef struct {
  Obj obj;
  NativeFn function;
} ObjNative;

// a pointer to a struct is a pointer to the struct's first field, so we can:
// - safely cast an ObjString to an Obj (upcast)
// - safely cast an Obj to and ObjString once we checked its type field (downcast)

struct ObjString {
  Obj obj;
  int length;
  char *chars;

  // cached hash code
  uint32_t hash;
};

ObjFunction *newFunction();

ObjNative *newNative(NativeFn function);

ObjString *takeString(char *chars, int length);
ObjString *copyString(const char *chars, int length);

void printObject(Value value);

static inline bool isObjType(
  Value value,
  ObjType type
) {
  return (
    IS_OBJ(value) &&
    AS_OBJ(value)->type == type
  );
}

#endif