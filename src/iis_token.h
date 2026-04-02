#ifndef IIS_TOKEN_H
#define IIS_TOKEN_H

#include <vector>

using namespace std;

/* Pointer to image sub-window */
typedef vector<vector<int>>* ptis;

/* Indexed image sub-window token */
typedef struct {
    ptis image;
    int index;
    int is_face; 		// 1 = F, 0 = NF
} iis_token;

#endif



