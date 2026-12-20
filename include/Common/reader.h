#ifndef READER_H
#define READER_H

#include "./types.h"

#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

const char *ReadFile(const char *file_name);


#endif