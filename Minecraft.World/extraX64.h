#pragma once

#include <stdint.h>
#include <cfloat>

// 4J Studios usaba 'byte' a lo largo de todo su motor pero enn Windows, 'byte' no es un tipo nativo, así que lo definimos aquí
typedef uint8_t byte;

typedef int8_t  int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;

typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;

// Definiciones de la API de Xbox / PS3 que podrían saltar
#define _XBOX
#define _XBOX360
#define XUSER_MAX_COUNT 4