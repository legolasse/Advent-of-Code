char board[150][150], board2[150][150];
int height = 0;
int width = 0;

bool canGoUp(int x, int y) {
  if(y == 0)
    return false;
  char c = board[y-1][x];
  return c == '.' || c == '|' || c == 'F' || c == '7';
}

bool mustGoUp(int x, int y) {
  if(y == 0)
    return false;
  char c = board[y-1][x];
  return c == '|' || c == 'F' || c == '7';
}

bool canGoDown(int x, int y) {
  if(y == height-1)
    return false;
  char c = board[y+1][x];
  return c == '.' || c == '|' || c == 'J' || c == 'L';
}

bool mustGoDown(int x, int y) {
  if(y == height-1)
    return false;
  char c = board[y+1][x];
  return c == '|' || c == 'J' || c == 'L';
}

bool canGoLeft(int x, int y) {
  if(x == 0)
    return false;
  char c = board[y][x-1];
  return c == '.' || c == '-' || c == 'F' || c == 'L';
}

bool mustGoLeft(int x, int y) {
  if(x == 0)
    return false;
  char c = board[y][x-1];
  return c == '-' || c == 'F' || c == 'L';
  }

  bool canGoRight(int x, int y) {
    if(x == width-1)
      return false;
    char c = board[y][x+1];
    return c == '.' || c == '-' || c == '7' || c == 'J';
  }

  bool mustGoRight(int x, int y) {
    if(x == width-1)
      return false;
    char c = board[y][x+1];
    return c == '-' || c == '7' || c == 'J';
  }

LL cost() {
  LL ret = 0;
  FORY(height) {
    FORX(width) {
      char c = board[y][x];
      LL costForCell;
      switch(c) {
        case '|': 
          costForCell = 2;
          break;
        case '-':
          costForCell = 3;
          break;
        case 'F':
          costForCell = 5;
          break;
        case '7':
          costForCell = 7;
          break;
        case 'L':
          costForCell = 11;
          break;
        case 'J':
          costForCell = 13;
          break;
        default:
          costForCell = 0;
          break;
      }
      ret += costForCell * (1 + y + 1000*x);
    } // FORX
  } // FORY
  return ret;
}

void printBoard() {
  FORY(height) {
    FORX(width) {
      char c = board[y][x];
      switch(c) {
        case '|':
          cout << "│";
          break;
        case '-':
          cout << "─";
          break;
        case 'F':
          cout << "┌";
          break;
        case '7':
          cout << "┐";
          break;
        case 'L':
          cout << "└";
          break;
        case 'J':
          cout << "┘";
          break;
        default:
          cout << c;
          break;
      }
    }
    cout << endl;
  }
}

bool relax1() {
  bool improved = false;
  FORY(height) {
    FORX(width) {
      char c = board[y][x];
      if(c != '.')
        continue;
      bool notUp = !canGoUp(x, y);
      bool notDown = !canGoDown(x, y);
      bool notLeft = !canGoLeft(x, y);
      bool notRight = !canGoRight(x, y);
      bool mustUp = mustGoUp(x, y);
      bool mustDown = mustGoDown(x, y);
      bool mustLeft = mustGoLeft(x, y);
      bool mustRight = mustGoRight(x, y);
      if((notUp && notDown) || (mustLeft && mustRight)) {
        board[y][x] = '-';
        improved = true;
      } else if((notLeft && notRight) || (mustUp && mustDown)) {
        board[y][x] = '|';
        improved = true;
      } else if((notLeft && notUp) || (mustRight && mustDown)) {
        board[y][x] = 'F';
        improved = true;
      } else if((notUp && notRight) || (mustDown && mustLeft)) {
        board[y][x] = '7';
        improved = true;
      } else if((notDown && notRight) || (mustUp && mustLeft)) {
        board[y][x] = 'J';
        improved = true;
      } else if((notDown && notLeft) || (mustUp && mustRight)) {
        board[y][x] = 'L';
        improved = true;
      }
    }
  }
  return improved;
}

bool walkOneStep(const PI &from, PI &p) {
  char c = board[p.second][p.first];
  if(c == '|') {
    if(from.YY == p.YY-1)
      p.YY++;
    else
      p.YY--;
    return true;
  }
  if(c == '-') {
    if(from.XX == p.XX-1)
      p.XX++;
    else
      p.XX--;
    return true;
  }
  if(c == 'F') {
    if(from.YY == p.YY+1)
      p.XX++;
    else
      p.YY++;
    return true;
  }
  if(c == '7') {
    if(from.XX == p.XX-1)
      p.YY++;
    else
      p.XX--;
    return true;
  }
  if(c == 'J') {
    if(from.YY == p.YY-1)
      p.XX--;
    else
      p.YY--;
    return true;
  }
  if(c == 'L') {
    if(from.YY == p.YY-1)
      p.XX++;
    else
      p.YY--;
    return true;
  }
  return false;
}

void walk(PI &from, PI &p) {
  int steps = 0;
  while(true) {
    PI pOld = p;
    if(!walkOneStep(from, p))
      return;
    from = pOld;
    steps++;
    if(steps > width * height) {
      cerr << "Exceeded maximum steps at " << p.first << "," << p.second << endl;
      exit(1);
    }
  }
}

// Heuristic: Check pairs next to each other:
bool relaxRight() {
  bool improved = false;
  FORY(height) {
    FORX(width-1) {
      char c = board[y][x];
      char cRight = board[y][x+1];
      if(!(c == '.' && cRight == '.'))
        continue; // Not ready to relax

      if(mustGoUp(x, y)) {
        // See where up leads to:
        PI pFrom(x,y), p(x,y-1);
        walk(pFrom, p);
        if(!(p.XX == x+1 && p.YY == y))
          continue;

        // Walked to the right neighbour:

        if(pFrom.XX == p.XX && pFrom.YY == p.YY-1) { // Walked in from above:
          // Check left point:
          if(!canGoLeft(x, y)) {
            board[y][x] = '|';
            improved = true;
          }
          else if(!canGoDown(x, y)) {
            board[y][x] = 'J';
            improved = true;
          }
          // Check right point:
          if(!canGoRight(x+1, y)) {
            board[y][x+1] = '|';
            improved = true;
          }
          else if(!canGoDown(x+1, y)) {
            board[y][x+1] = 'L';
            improved = true;
          }
        }
        
        if(pFrom.XX == x+2 && pFrom.YY == y) { // Walked in from the right:
          // Check left point:
          if(!canGoLeft(x, y))
            board[y][x] = '|';
          else if(!canGoDown(x, y))
            board[y][x] = 'J';
          // Right point can only be F:
          board[y][x+1] = 'F';
          improved = true;
        }
      }

      if(mustGoLeft(x, y)) {
        // See where left leads to:
        PI pFrom(x,y), p(x-1,y);
        walk(pFrom, p);
        if(!(p.XX == x+1 && p.YY == y))
          continue; // Did not walk to right neighbour

        if(pFrom.XX == p.XX && pFrom.YY == p.YY-1) { // Walked in from above:
          // Check right point:
          if(!canGoRight(x+1, y))
            board[y][x+1] = '|';
          else if(!canGoDown(x+1, y))
            board[y][x+1] = 'L';
          // Left point can only be 7:
          board[y][x] = '7';
          improved = true;
        }

        if(pFrom.XX == p.XX && pFrom.YY == p.YY+1) { // Walked in from below:
          // Check right point:
          if(!canGoRight(x+1, y))
            board[y][x+1] = '|';
          else if(!canGoUp(x+1, y))
            board[y][x+1] = 'F';
          // Left point can only be J:
          board[y][x] = 'J';
          improved = true;
        }

        if(pFrom.XX == p.XX+1 && pFrom.YY == p.YY) { // Walked in from the right:
          // Check left point:
          if(!canGoUp(x, y)) {
            board[y][x] = '7';
            improved = true;
          }
          else if(!canGoDown(x, y)) {
            board[y][x] = 'J';
            improved = true;
          }
          // Check right point:
          if(!canGoUp(x+1, y)) {
            board[y][x+1] = 'F';
            improved = true;
          }
          else if(!canGoDown(x+1, y)) {
            board[y][x+1] = 'L';
            improved = true;
          }
        }

      }

    }
  }
  return improved;
}

bool checkBoardComplete() {
  int countDots = 0;
  FORY(height) {
    FORX(width) {
      if(board[y][x] == '.')
        countDots++;
    }
  }
  if(countDots > 0) {
    cout << "There are " << countDots << " failures remaining." << endl;
    return false;
  }
  return true;
}

char rotateChar90(char c) {
  switch(c) {
    case '|': return '-';
    case '-': return '|';
    case '7': return 'J';
    case 'J': return 'L';
    case 'L': return 'F';
    case 'F': return '7';
    default: return c;
  }
}

void rotateBoard90() {
  FORY(height) {
    FORX(width) {
      board2[y][x] = rotateChar90(board[height-1-x][y]);
    }
  }
  swap(board, board2);
}

int main() {
  // Read input:
  string s;
  while(getline(cin, s)) {
    if(s.empty())
      break;
    width = s.size();
    FORX(width)
      board[height][x] = s[x];
    height++;
  }

  // Part 1:
  while(relax1())
    ;
  cout << "Part 1 board:" << endl;
  printBoard();
  cout << "Answer 1: " << cost() << endl;

  // Part 2:
  bool improved = true;
  while(improved) {
    improved = false;
    FORI(4) { // Rotate 4 times due to cost calculation
      improved |= relax1() || relaxRight();
      rotateBoard90(); // Rotate to avoid having to write more of those complicated relax methods
    }
  }
  cout << "Part 2 board:" << endl;
  printBoard();
  if(!checkBoardComplete())
    return 2;
  cout << "Answer 2: " << cost() << endl;
}
