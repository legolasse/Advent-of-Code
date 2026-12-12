LL cost[20][20];

struct Room {
  char name;
  vector<string> recursive;
  vector<string> mundane;
};

typedef map<char, Room> RoomMap;
RoomMap rooms;
int width;

PI positions[4];
int dijkstraPositions[4]; 

typedef pair<PI, PI> PI2;
typedef map<PI2, LL> CostMap;
typedef map<char, CostMap> RoomCostMap;

map<int, RoomCostMap> costCache;

LL computeCost0(char roomName, PI from, PI to) {
  // Implement the base cost calculation here
  FORY(width) {
    FORX(width) {
      cost[y][x] = -1;
    }
  }
  cost[from.YY][from.XX] = 1;
  const Room &room = rooms[roomName];
  bool improved = true;
  while(improved) {
    improved = false;
    FORY(width) {
      FORX(width) {
        LL c = cost[y][x];
        if(c == -1) continue;
        if(y > 0 && cost[y-1][x] == -1 && room.mundane[y-1][x] == '.') { cost[y-1][x] = c + 1; improved = true; }
        if(y < width-1 && cost[y+1][x] == -1 && room.mundane[y+1][x] == '.') { cost[y+1][x] = c + 1; improved = true; }
        if(x > 0 && cost[y][x-1] == -1 && room.mundane[y][x-1] == '.') { cost[y][x-1] = c + 1; improved = true; }
        if(x < width-1 && cost[y][x+1] == -1 && room.mundane[y][x+1] == '.') { cost[y][x+1] = c + 1; improved = true; }
      }
    }
  }
  return cost[to.YY][to.XX];
}

string decodeDijkstraNode(int node) {
  int W = width+1;
  if(node < 1000) {
    int y = node / W;
    int x = node % W;
    return "| " + to_string(x) + "," + to_string(y);
  } else {
    node -= 1000;
    int y = node / W;
    int x = node % W;
    return "- " + to_string(x) + "," + to_string(y);
  }
}

LL runDijkstra(const map<PI, LL> &edges, int from, int to) {
  map<int, LL> dist;
  dist[from] = 0;

  set<pair<LL, int>> pq;
  pq.insert({0, from});

  while(!pq.empty()) {
    set<pair<LL, int>>::iterator it = pq.begin();
    pair<LL, int> p = *it;
    pq.erase(it);

    LL d = p.first;
    int u = p.second;
 
    if(u == to)
      return d; // DONE!
 
    if(d > dist[u])
      continue;

    for(map<PI, LL>::const_iterator it = edges.begin(); it != edges.end(); ++it) {
      const PI &edge = it->first;
      LL cost = it->second;
      int v;

      if(edge.second == u) {
        v = edge.first; // This line may need adjustment depending on how edges are stored
      }
      else if(edge.first == u) {
        v = edge.second;
      }
      else
        continue;

      if(dist.find(v) == dist.end() || d + cost < dist[v]) {
        dist[v] = d + cost;
        pq.insert(pair<LL, int>(dist[v], v));
      }
    }
  }

  return -1;
}

// Dijkstra nodes correspond to walls between rooms: | in 0 to 999 and - from 1000
// (width+1)*y+x          for |
// 1000 + ((width+1)*y+x) for -
void addEdge(char t, map<PI, LL> &edges, CostMap &cm, PI from, PI to, int u, int v) {
  if(cm.find(PI2(from, to)) == cm.end()) {
    return; // No cost for edge
  }
  const LL c = cm[PI2(from, to)];
  if(c == -1)
    return;
  edges[PI(u, v)] = c;
  edges[PI(v, u)] = c;
}

void computeCostUsingDijkstra(char roomName, int depth) {
  // Extract edges:
  const Room &room = rooms[roomName];
  map<PI, LL> edges;
  int W = width+1;
  FORY(width) {
    FORX(width) {
      char r = room.recursive[y][x];
      if(costCache.find(depth-1) == costCache.end() || costCache[depth-1].find(r) == costCache[depth-1].end()) {
        cerr << "Cache error!" << endl;
        exit(1);
      }
      CostMap &cm = costCache[depth-1][r];

      // -
      addEdge('-', edges, cm, PI(0, width/2), PI(width-1, width/2), W*y+x, W*y+x+1);
      // |
      addEdge('|', edges, cm, PI(width/2, 0), PI(width/2, width-1), 1000 + (W*y+x), 1000 + (W*(y+1)+x));
      // F
      addEdge('F', edges, cm, PI(width/2, width-1), PI(width-1, width/2), 1000 + (W*(y+1)+x), W*y+(x+1));
      // L
      addEdge('L', edges, cm, PI(width/2, 0), PI(width-1, width/2), 1000 + (W*y+x), W*y+(x+1));
      // J
      addEdge('J', edges, cm, PI(0, width/2), PI(width/2, 0), W*y+x, 1000 + (W*y+x));
      // 7
      addEdge('7', edges, cm, PI(0, width/2), PI(width/2, width-1), W*y+x, 1000 + (W*(y+1)+x));
    }
  }

  FORI(4) {
    for(int j = i+1; j < 4; j++) {
      LL c = runDijkstra(edges, dijkstraPositions[i], dijkstraPositions[j]);

      costCache[depth][roomName][PI2(positions[i], positions[j])] = c;
      costCache[depth][roomName][PI2(positions[j], positions[i])] = c;
    }
  }
}

void buildCostCache(int depth) {
  // Set up the 4 relevant positions:
  positions[0] = PI(0, width/2);
  positions[1] = PI(width/2, 0);
  positions[2] = PI(width/2, width-1);
  positions[3] = PI(width-1, width/2);
  // Set up the 4 Dijkstra positions:
  int W = width+1; 
  dijkstraPositions[0] = W*(width/2)+0; // Left |
  dijkstraPositions[1] = 1000 + (W*0+width/2); // Top -
  dijkstraPositions[2] = 1000 + (W*(width)+width/2); // Bottom -
  dijkstraPositions[3] = W*(width/2)+width; // Right |

  // Build for depth 0:
  FORIT(RoomMap, rooms) {
    char roomName = it->first;
    CostMap costMap;

    FORI(4) {
      PI from = positions[i];
      FORJ(4) {
        if(i == j)
          continue;
        PI to = positions[j];
        LL c = computeCost0(roomName, from, to);
        if(c != -1)
          costMap[PI2(from, to)] = c;
      }
    }
    costCache[0][roomName] = costMap;
  }

  // Build remaining layers:
  for(int d = 1; d <= depth; d++) {
    FORIT(RoomMap, rooms) {
      char roomName = it->first;
      computeCostUsingDijkstra(roomName, d);
    }
  }
}

int main() {
  // Read input:
  string line;
  while(getline(cin, line)) {
    if(line.empty())
      break;

    char roomName = line[line.size()-3];
    getline(cin, line); // Empty

    Room room;
    room.name = roomName;

    // Read the rooms:

    // Recursive:
    getline(cin, line);
    room.recursive.push_back(line);
    width = (int)line.size();
    FORI(width-1) {
      getline(cin, line);
      room.recursive.push_back(line)  ;
    }
    getline(cin, line); // Empty

    // Mundane:
    FORI(width) {
      getline(cin, line);
      room.mundane.push_back(line);
    }
    rooms[roomName] = room;
    getline(cin, line); // Empty
    getline(cin, line); // Empty
  }

  int maxDepth = 9;
  buildCostCache(maxDepth);

  cout << "Answer 1: " << (costCache[maxDepth]['T'][PI2(positions[0], positions[3])]-1) << endl;
}
