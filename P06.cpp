typedef set<int> SI;
typedef map<int,SI> M;

int grid[41][41];
map<int,PI> gridPositions;

void getOuterRing(const M &m, set<int> &ring) {
  FORIT(M, m) {
    int a = it->first;
    const SI &s = it->second;
    int n = (int)s.size();
    if(n == 2 || n == 3) {
      ring.insert(a);
    }
  }
}

void removeOuterRing(M &m, int &lastNode) {
  // Identify outer ring:
  set<int> ring;
  getOuterRing(m, ring);

  // Actually remove ring:
  M m2;
  FORIT(M, m) {
    int a = it->first;
    if(ring.find(a) != ring.end()) {
      continue; // Part of ring
    }
    lastNode = a;
    const SI &s = it->second;
    FORIT2(SI, s) {
      if(ring.find(*it2) == ring.end())
        m2[a].insert(*it2);
    }
  }
  m = m2;
}

void getCorners(const M &m, set<int> &corners) {
  FORIT(M, m) {
    int a = it->first;
    const SI &s = it->second;
    int n = (int)s.size();
    if(n == 2) {
      corners.insert(a);
    }
  }
}

bool addRow(int y, M &m) {
  vector<PI> row; // node -> neighbour
  // Find row:
  FORIT(M, m) {
    int a = it->first;
    if(gridPositions.find(a) != gridPositions.end())
      continue; // Already placed.    
    const SI &s = it->second;
    FORIT2(SI, s) {
      int b = *it2;
      if(gridPositions.find(b) != gridPositions.end()) {
        // Placed neighbour:
        row.push_back(PI(a,b));
        //cout << " Placing " << a << " below " << b << endl;
        break;
      }
    }
  }
  FORIT(vector<PI>, row) {
    int a = it->first;
    int b = it->second;
    PI pb = gridPositions[b];
    PI pa = PI(pb.XX, pb.YY+1);
    gridPositions[a] = pa;
  }
  return !row.empty();
}

void part2(M &m) {
  // Find first corner:
  set<int> corners, ring, row;
  getCorners(m, corners);
  int a = *corners.begin();
  gridPositions[a] = PI(0,0);
  row.insert(a);
  getOuterRing(m, ring);
  // Place first row:
  int sideLength = m.size() == 9 ? 3 : 41; // TODO: Use sqrt instead.
  for(int x = 1; true; x++) {
    PI px = PI(x,0);
    // Find node b in ring that connects to a:
    FORIT(set<int>, ring) {
      int b = *it;
      if(gridPositions.find(b) != gridPositions.end()) {
        continue; // Already placed
      }
      if(m[a].find(b) == m[a].end()) {
        continue;
      }
      // a and b connect:
      //cout << "  " << b << " in first row after " << a << endl;
      gridPositions[b] = px;
      row.insert(b);
      a = b;
      break;
    }
    if(corners.find(a) != corners.end())
      break; // Corner found;
  }

  for(int y = 1; addRow(y, m); y++) {
    //cout << " row added" << endl;
  }

  /*
    The light with ID 1 goes at coordinates 47,30.
    The light with ID 2 goes at coordinates 29,59.
    The light with ID 3 goes at coordinates 56,35.
    Need to find position of light 2026
  */
  PI p1 = gridPositions[1], pp1 = sideLength == 3 ? PI(11,20) : PI(47,30);
  PI p2 = gridPositions[2], pp2 = sideLength == 3 ? PI(10,22) : PI(29,59);
  //PI p3 = gridPositions[3], pp3 = sideLength == 3 ? PI(12,20) : PI(56,35);
  PI p2026 = gridPositions[sideLength == 3 ? 7 : 2026];

  // Find match p1 -> p2 matching pp:
  cout << "P1   : " << p1.XX << "," << p1.YY << " -> " << pp1.XX << "," << pp1.YY << endl;
  cout << "P2   : " << p2.XX << "," << p2.YY << " -> " << pp2.XX << "," << pp2.YY << endl;
  //cout << "P3   : " << p3.XX << "," << p3.YY << " -> " << pp3.XX << "," << pp3.YY << endl;
  cout << "P2026: " << p2026.XX << "," << p2026.YY << " ->" << endl;

  int dx = p2026.XX - p1.XX;
  int dy = p2026.YY - p1.YY;
  cout << "dx = " << dx << endl;
  cout << "dy = " << dy << endl;

  bool negateDX = SIGN(pp2.XX-pp1.XX) != SIGN(p2.XX-p1.XX);
  bool negateDY = SIGN(pp2.YY-pp1.YY) != SIGN(p2.YY-p1.YY);
  bool shouldSwapXY = ABS(p2.XX-p1.XX) != ABS(pp2.XX-pp1.XX);

  if(shouldSwapXY) {
    cout << "Swapping dx and dy" << endl;
    swap(dx,dy);
  }
  if(negateDX) {
    cout << "Negating dx!" << endl;
    dx = -dx;
  }
  if(negateDY) {
    cout << "Negating dy!" << endl;
    dy = -dy;
  }
  cout << "dx = " << dx << endl;
  cout << "dy = " << dy << endl;

  int x = pp1.XX + dx;
  int y = pp1.YY + dy;
  cout << "Answer 2: " << x << "," << y << endl;
}

int main() {
  LL answer1 = 0;
  FORX(41) {
    FORY(41)
      grid[y][x] = -1;
  }

  // Part 1:
  string s;
  M m, m2;

  while(cin >> s) {
    // s consists of number dash, then comma-separated numbers: So remove all non-digits:
    FORUI(s.size()) {
      if(!(s[i] >= '0' && s[i] <= '9'))
        s[i] = ' ';
    }
    stringstream ss; ss << s;
    int a, b;
    ss >> a;
    while(ss >> b) {
      m[a].insert(b);
      m[b].insert(a);
      //cout << " " << a << "-" << b << endl;
    }
  }
  cout << "Read " << m.size() << " lights" << endl;
  m2 = m;
  // Should be 41 * 41...

  while(true) {
    int lastNode;
    removeOuterRing(m, lastNode);
    if(m.empty()) {
      answer1 = lastNode;
      break;
    }
  }
  cout << "Answer 1: " << answer1 << endl;

  // Part 2:
  part2(m2);
}
