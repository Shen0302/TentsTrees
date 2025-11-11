#include "tentstrees.h"

int tentsRequired(board* p); // calculate the number of required tents
int tentsEachRow(board* p, int row);
int tentsEachCol(board* p, int col);
bool isUnknown(char c); // whether the cell is known
bool isTent(char c); // wheteher the cell is tents
bool isTree(char c); // whether the cell is tree
bool is_1unknown_0tent(board* p,int row, int col); // whether the tree's 4 related cells are only 1 unkonwn and 0 tent
bool inBounds(int row, int col); // whether the cell in bound (row/col > 0 && row/col < BSIZE)
bool rule01(board* p);
bool rule02(board* p);
bool rule03(board* p);
bool rule04(board* p);
bool rule05(board* p);

void test(void)
{
    // --- 1. Test inBounds() ---
    assert(inBounds(0, 0) == true);                  // Top-left corner
    assert(inBounds(BSIZE - 1, BSIZE - 1) == true);  // Bottom-right corner
    assert(inBounds(BSIZE / 2, BSIZE / 2) == true);  // Middle
    assert(inBounds(-1, 0) == false);                // Out of bounds (top)
    assert(inBounds(0, -1) == false);                // Out of bounds (left)
    assert(inBounds(BSIZE, 0) == false);             // Out of bounds (bottom)
    assert(inBounds(0, BSIZE) == false);             // Out of bounds (right)
    assert(inBounds(BSIZE, BSIZE) == false);         // Out of bounds (bottom-right)

    // --- 2. Test is...() helper functions ---
    assert(isUnknown(unknown) == true);
    assert(isUnknown(' ') == true);
    assert(isUnknown(grass) == false);
    assert(isTent(tent) == true);
    assert(isTent('+') == true);
    assert(isTent(tree) == false);
    assert(isTree(tree) == true);
    assert(isTree('*') == true);
    assert(isTree(unknown) == false);

    // --- 3. Test counting functions (tentsEachRow/Col) ---
    // All tests here only use indices 0-3, safe for BSIZE=4 and BSIZE=6
    board b; // Declare a board for testing
    int r, c;

    // Fill the entire board with grass '.'
    for (r = 0; r < BSIZE; r++) {
        for (c = 0; c < BSIZE; c++) {
            b.f[r][c] = grass;
        }
    }

    // --- Test tentsEachRow() ---
    assert(tentsEachRow(&b, 0) == 0); // Empty row
    
    b.f[0][0] = tent;
    assert(tentsEachRow(&b, 0) == 1); // 1 tent
    
    b.f[0][1] = tree;
    b.f[0][2] = tent;
    b.f[0][3] = unknown;
    assert(tentsEachRow(&b, 0) == 2); // 2 tents (ignore tree and unknown)
    
    b.f[1][0] = tent;
    b.f[1][1] = tent;
    b.f[1][2] = tent;
    b.f[1][3] = grass;
    assert(tentsEachRow(&b, 1) == 3); // 3 tents

    // --- Test tentsEachCol() ---
    // Based on the board state from row tests:
    // b.f[0][0] = '+', b.f[1][0] = '+'
    assert(tentsEachCol(&b, 0) == 2); 
    // b.f[0][1] = '*', b.f[1][1] = '+'
    assert(tentsEachCol(&b, 1) == 1);
    // b.f[0][2] = '+', b.f[1][2] = '+'
    assert(tentsEachCol(&b, 2) == 2);
    // b.f[0][3] = ' ', b.f[1][3] = '.'
    assert(tentsEachCol(&b, 3) == 0);

    // --- 4. Test is_1unknown_0tent() ---
    // This test uses indices 0, 1, and 2, which are safe for BSIZE=4
    
    // Clear the board to ensure this test is self-contained
    for (r = 0; r < BSIZE; r++) {
        for (c = 0; c < BSIZE; c++) {
            b.f[r][c] = grass;
        }
    }
    
    // Place a tree at (1, 1). 
    // 4 neighbours are (0,1), (2,1), (1,0), (1,2)
    b.f[1][1] = tree;

    // Case 1 (True): 1 unknown, 0 tents
    b.f[1][0] = unknown; // ' ' to the left
    assert(is_1unknown_0tent(&b, 1, 1) == true);

    // Case 2 (False): 2 unknowns, 0 tents
    b.f[0][1] = unknown; // ' ' above
    assert(is_1unknown_0tent(&b, 1, 1) == false);

    // Case 3 (False): 1 unknown, 1 tent
    b.f[0][1] = tent; // '+' above
    assert(is_1unknown_0tent(&b, 1, 1) == false);
    
    // Case 4 (False): 0 unknowns, 1 tent
    b.f[1][0] = grass; // Remove unknown
    assert(is_1unknown_0tent(&b, 1, 1) == false);

    // Case 5 (False): 0 unknowns, 0 tents
    b.f[0][1] = grass; // Remove tent
    assert(is_1unknown_0tent(&b, 1, 1) == false);

    // Case 6 (Edge Case): Tree at (0, 0)
    // Neighbours are only (0,1) and (1,0)
    b.f[1][1] = grass; // Clear the middle tree
    b.f[0][0] = tree;

    // 6a (True): 1 unknown, 0 tents
    b.f[0][1] = unknown;
    assert(is_1unknown_0tent(&b, 0, 0) == true);
    
    // 6b (False): 2 unknowns, 0 tents
    b.f[1][0] = unknown;
    assert(is_1unknown_0tent(&b, 0, 0) == false);

    // 6c (False): 1 unknown, 1 tent
    b.f[1][0] = tent;
    b.f[0][1] = unknown;
    assert(is_1unknown_0tent(&b, 0, 0) == false);

}

bool inputboard(char* s, char* top, char* side, board* p)
{
    if((s==NULL)||(top==NULL) || (side==NULL) ||(p==NULL)){
        return false;
    }
    // length of s != BSIZE * BSIZE + (BSIZE-1) || strlen(top) != BSIZE || strlen(size) != BSIZE
    if(strlen(s) != BSIZE * BSIZE + (BSIZE-1)){
        return false;
    }
    if((strlen(top) != BSIZE) || strlen(side) != BSIZE){
        return false;
    }
    // String too long 
    int i = 0, j = 0;
    for(i = 0; i < BSIZE;i++){
        int count = 0;
        while(s[j] != '|' && s[j] != '\0'){
            count++;
            j++;
        }
        if(count != BSIZE){
            return false;
        }
        if(s[j] == '|'){
            j++;
        }
    }
    // Invalid square ('N')
    // Only unknown or tree squares allowed on input, not grass
    char c = 0;
    i = 0;
    for(i = 0; s[i] != '\0';i++){
        c = s[i];
        if(c != unknown && c != tree && c != sep){
            return false;
        }
    }
    // Total tens per row (6), not same as per column (7)
    i = 0;
    j = 0;
    int top_sum = 0, side_sum = 0;
    while(top[i] != '\0'){
        if(!isdigit(top[i])){
            return false;
        }
        top_sum += top[i] - '0';
        i++;
    }
    while(side[j] != '\0'){
        if(!isdigit(side[j])){
            return false;
        }
        side_sum += side[j] - '0';
        j++;
    }
    if(top_sum != side_sum){
        return false;
    }

    //===============================
    //place input to the board
    int k = 0;
    //int len = strlen(s);
    for(i = 0; i < BSIZE;i++){
        for(j = 0; j < BSIZE;j++){
            while(s[k] == sep){
                k++;
            }
            p->f[i][j] = s[k++];
        }
    }
    for(i = 0; i < BSIZE;i++){
        p->tents_col[i] = top[i] - '0';
        p->tents_row[i] = side[i] - '0';
    }

    return true;
}

bool solve(board* p)
{
    if(p == NULL){
        return false;
    }

    bool changed = true;
    int row = 0, col = 0;
    // Apply rules repeated util no more changes can be made
    while(changed){
        changed = false;
        if(rule01(p)){
            changed = true;
        }
        if(rule02(p)){
            changed = true;
        }
        if(rule03(p)){
            changed = true;
        }
        if(rule04(p)){
            changed = true;
        }
        if(rule05(p)){
            changed = true;
        }
    }
    // After no more rules apply, check if the board is solved
    for(row = 0; row < BSIZE; row++){
        if(tentsEachRow(p,row) != p->tents_row[row]){
            return false;
        }   
    }
    for(col = 0; col < BSIZE; col++){
        if(tentsEachCol(p,col) != p->tents_col[col]){
            return false;
        }    
    }
    return true;
}

bool board2str(board b, char* s)
{
    if(s == NULL){
        return false;
    }
    int row = 0, col = 0;
    int i = 0;
    for(row = 0; row < BSIZE; row++){
        for(col = 0; col < BSIZE;col++){
            s[i++] = b.f[row][col];
        }
        if(row < BSIZE - 1){
            s[i++] = sep;
        }
    }
    s[i] = '\0';
    return true;
}

bool rule01(board* p){
    bool changed = false;
    int row = 0, col = 0;
    
    // Check rows
    for(row = 0; row < BSIZE;row++){
        if(tentsEachRow(p,row) == p->tents_row[row]){
            for(col = 0; col < BSIZE;col++){
                if(isUnknown(p->f[row][col])){
                p->f[row][col] = grass;
                changed = true;
                }
            }
        }
    }
    // Check Columns
    for(col = 0; col < BSIZE;col++){
        if(tentsEachCol(p,col) == p->tents_col[col]){
            for(row = 0; row < BSIZE;row++){
                if(isUnknown(p->f[row][col])){
                p->f[row][col] = grass;
                changed = true;
                }
            }
        }
    }
    return changed;
}

bool rule02(board* p){
    int row = 0, col = 0;
    bool changed = false;
    for(row = 0; row < BSIZE;row++){
        for(col = 0; col < BSIZE;col++){
            if(isUnknown(p->f[row][col])){
                if((!inBounds(row-1,col) || !isTree(p->f[row-1][col])) &&
                (!inBounds(row+1,col) || !isTree(p->f[row+1][col])) &&
                (!inBounds(row,col-1) || !isTree(p->f[row][col-1])) &&
                (!inBounds(row,col+1) || !isTree(p->f[row][col+1]))){
                    p->f[row][col] = grass;
                    changed = true;
                }
            }   
        }
    }
    return changed;
}

bool rule03(board* p){
    bool changed = false;
    int row = 0, col = 0;
    // Check Rows
    for(row = 0; row < BSIZE;row++){
        int unknown_in_row = 0;
        int tents_in_row = tentsEachRow(p,row);
        for(col = 0; col < BSIZE;col++){
            if(isUnknown(p->f[row][col])){
                unknown_in_row++;
            }
        }
        int tents_needed = p->tents_row[row] - tents_in_row;
        if(tents_needed > 0 && tents_needed == unknown_in_row){
            for(col = 0; col < BSIZE;col++){
                if(isUnknown(p->f[row][col])){
                p->f[row][col] = tent;
                changed = true;
                }
            }
        }
    }
    //Check Columns
    for(col = 0; col < BSIZE;col++){
        int unknowns_in_col = 0;
        int tents_in_col = tentsEachCol(p,col);
        for(row = 0; row < BSIZE;row++){
            if(isUnknown(p->f[row][col])){
                unknowns_in_col++;
            }
        }
        int tents_needed = p->tents_col[col] - tents_in_col;
        if(tents_needed > 0 && tents_needed == unknowns_in_col){
            for(row = 0; row < BSIZE; row++){
                if(isUnknown(p->f[row][col])){
                p->f[row][col] = tent;
                changed = true;
                }
            }
        }
    }
    return changed;
}

bool rule04(board* p){
    int row = 0, col = 0;
    bool changed = false;
    for(row = 0; row < BSIZE; row++){
        for(col = 0; col < BSIZE; col++){
            if(isTent(p->f[row][col])){
                if(inBounds(row-1,col-1) && isUnknown(p->f[row-1][col-1])){
                    p->f[row-1][col-1] = grass;
                    changed = true;
                }
                if(inBounds(row-1,col) && isUnknown(p->f[row-1][col])){
                    p->f[row-1][col] = grass;
                    changed = true;
                }
                if(inBounds(row-1,col+1) && isUnknown(p->f[row-1][col+1])){
                    p->f[row-1][col+1] = grass;
                    changed = true;
                }
                if(inBounds(row,col-1) && isUnknown(p->f[row][col-1])){
                    p->f[row][col-1] = grass;
                    changed = true;
                }
                if(inBounds(row,col+1) && isUnknown(p->f[row][col+1])){
                    p->f[row][col+1] = grass;
                    changed = true;
                }
                if(inBounds(row+1,col-1) && isUnknown(p->f[row+1][col-1])){
                    p->f[row+1][col-1] = grass;
                    changed = true;
                }
                if(inBounds(row+1,col) && isUnknown(p->f[row+1][col])){
                    p->f[row+1][col] = grass;
                    changed = true;
                }
                if(inBounds(row+1,col+1) && isUnknown(p->f[row+1][col+1])){
                    p->f[row+1][col+1] = grass;
                    changed = true;
                }
            }
        }
    }
    return changed;
}

bool rule05(board* p){
    int row = 0, col = 0;
    bool changed = false;
    for(row = 0;row < BSIZE;row++){
        for(col = 0; col < BSIZE; col++){
            if(isTree(p->f[row][col])) {
                if(is_1unknown_0tent(p,row,col)) {
                    if(inBounds(row-1,col) && isUnknown(p->f[row-1][col])) {
                        p->f[row-1][col] = tent;
                        changed = true;
                    }
                    if(inBounds(row,col-1) && isUnknown(p->f[row][col-1])) {
                        p->f[row][col-1] = tent;
                        changed = true;
                    }
                    if(inBounds(row, col+1) && isUnknown(p->f[row][col+1])) {
                        p->f[row][col+1] = tent;
                        changed = true;
                    }
                    if(inBounds(row+1,col) && isUnknown(p->f[row+1][col])) {
                        p->f[row+1][col]= tent;
                        changed = true;
                    }
                }
            }
        }
    }
    return changed;
}

int tentsRequired(board* p){
    int row = 0;
    int tents_required = 0;
    for(row = 0; row < BSIZE;row++){
        tents_required += p->tents_row[row];
    }
    return tents_required;
}

bool isUnknown(char c){
    return c == unknown;
}

bool isTent(char c){
    return c == tent;
}
bool isTree(char c){
    return c == tree;
}

bool inBounds(int row, int col){
    return row >= 0 && col >= 0 && row < BSIZE && col < BSIZE;
}

bool is_1unknown_0tent(board* p,int row, int col){
    int num_unknown = 0;
    int num_tent = 0;
    // the num of unkonwn
    if(inBounds(row-1,col) && isUnknown(p->f[row-1][col])){
        num_unknown += 1;
    }
    if(inBounds(row,col -1) && isUnknown(p->f[row][col-1])){
        num_unknown += 1;
    }
    if(inBounds(row,col+1) && isUnknown(p->f[row][col+1])){
        num_unknown += 1;
    }
    if(inBounds(row+1,col) && isUnknown(p->f[row+1][col])){
        num_unknown += 1;
    }
    // the num of tents
    if(inBounds(row-1,col) && isTent(p->f[row-1][col])){
        num_tent += 1;
    }
    if(inBounds(row,col-1) && isTent(p->f[row][col-1])){
        num_tent += 1;
    }
    if(inBounds(row,col+1) && isTent(p->f[row][col+1])){
        num_tent += 1;
    }
    if(inBounds(row+1,col) && isTent(p->f[row+1][col])){
        num_tent += 1;
    }
    
    return (num_unknown == 1 && num_tent == 0);
}

int tentsEachRow(board* p,int row){
    int col = 0;
    int sum_tents_each_row = 0;
    
    for(col = 0; col < BSIZE;col++){
        if(isTent(p->f[row][col])){
            sum_tents_each_row += 1;
        }
    }
    return sum_tents_each_row;
}

int tentsEachCol(board* p, int col){
    int row = 0;
    int sum_tents_each_col = 0;
    
    for(row = 0; row < BSIZE;row++){
        if(isTent(p->f[row][col])){
            sum_tents_each_col += 1;
        }
    }
    return sum_tents_each_col;
}


