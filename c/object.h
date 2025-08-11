#ifndef clox_object_h
#define clox_object_h

#include "common.h"
#include "chunk.h"
#include "table.h"
#include "value.h"

// assume a value is an object and get its type
#define OBJ_TYPE(value) (AS_OBJ(value)->type)

// is the value a string object?
#define IS_STRING(value) isObjType(value, OBJ_STRING)

// is the value a bound method object?
#define IS_BOUND_METHOD(value) isObjType(value, OBJ_BOUND_METHOD)

// is the value a class object?
#define IS_CLASS(value) isObjType(value, OBJ_CLASS)

// is the value a closure object?
#define IS_CLOSURE(value) isObjType(value, OBJ_CLOSURE)

// is the value a function object?
#define IS_FUNCTION(value) isObjType(value, OBJ_FUNCTION)

// is the value an instance object?
#define IS_INSTANCE(value) isObjType(value, OBJ_INSTANCE)

// is the value a native function object?
#define IS_NATIVE(value) isObjType(value, OBJ_NATIVE)

// assume a value is a string object
#define AS_STRING(value) ((ObjString *)AS_OBJ(value))

// assume a value is a bound method object
#define AS_BOUND_METHOD(value) ((ObjBoundMethod *)AS_OBJ(value))

// assume a value is a class object
#define AS_CLASS(value) ((ObjClass *)AS_OBJ(value))

// assume a value is a closure object
#define AS_CLOSURE(value) ((ObjClosure *)AS_OBJ(value))

// assume a value is a function object
#define AS_FUNCTION(value) ((ObjFunction *)AS_OBJ(value))

// assume a value is an instance object
#define AS_INSTANCE(value) ((ObjInstance *)AS_OBJ(value))

// assume a value is a native function object
#define AS_NATIVE(value) (((ObjNative *)AS_OBJ(value))->function)

// assume a value is a string object and then access its char array
#define AS_CSTRING(value) (((ObjString *)AS_OBJ(value))->chars)

typedef enum {
  OBJ_BOUND_METHOD,
  OBJ_CLASS,
  OBJ_CLOSURE,
  OBJ_FUNCTION,
  OBJ_INSTANCE,
  OBJ_NATIVE,
  OBJ_STRING,
  OBJ_UPVALUE,
} ObjType;

struct Obj {
  ObjType type;

  bool isMarked;

  // intrusive linked list
  struct Obj *next;
};

typedef struct {
  Obj obj;

  int arity;

  int upvalueCount;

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

typedef struct ObjUpvalue {
  Obj obj;

  // we don't own this
  Value *location;

  // the value we are closing over
  Value closed;

  // intrusive linked list
  struct ObjUpvalue *next;
} ObjUpvalue;

typedef struct {
  Obj obj;

  // we do not own this
  ObjFunction *function;

  ObjUpvalue **upvalues;
  int upvalueCount; // gc might need to know this after our ObjFunction has already been freed, so we store it too
} ObjClosure;

typedef struct {
  Obj obj;
  ObjString *name;
  Table methods;
} ObjClass;

typedef struct {
  Obj obj;
  ObjClass *klass;
  Table fields;
} ObjInstance;

typedef struct {
  Obj obj;
  Value receiver;
  ObjClosure *method;
} ObjBoundMethod;

ObjBoundMethod *newBoundMethod(Value receiver, ObjClosure *method);

ObjClass *newClass(ObjString *name);

ObjClosure *newClosure(ObjFunction *function);

ObjFunction *newFunction();

ObjInstance *newInstance(ObjClass *klass);

ObjNative *newNative(NativeFn function);

ObjString *takeString(char *chars, int length);
ObjString *copyString(const char *chars, int length);

ObjUpvalue *newUpvalue(Value *slot);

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