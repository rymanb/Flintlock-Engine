/******************************************************************************
// Filename: stdafx.h
// Authors : 
// Course : GAM100F21
// All content © 2021 DigiPen(USA) Corporation, all rights reserved.

******************************************************************************/
#pragma once

/* disable warnings for single-line comments, since Microsoft's stdlib, etc use those extensively */
#pragma warning(push)
#pragma warning(disable : 4001)

#include "targetver.h" /* required by Windows */

#include <stdlib.h> /* NULL, malloc/free */
#include <stdio.h> /* printf, fgets */
#include <stdbool.h> /* bool */
#include <string.h> /* strcmp, strcpy_s, strtok_s */

/* 
 * Used to clean /W4 unused parameters for functions that must match a function-pointer type 
 * NOTE: copied from winnt.h, but we don't want to include that here, otherwise 
 */
#define UNREFERENCED_PARAMETER(P) (P)

/* pop the warning-disable */
#pragma warning(pop)