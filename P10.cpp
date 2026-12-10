typedef vector<string> Problem;

void printProblem(const Problem &problem) {
  FORIT(Problem, problem) {
    cout << *it << endl;
  }
  cout << endl;
}

void splitProblem(const Problem &problem, vector<Problem> &subProblems) {
  vector<int> splitColumns;  
  int width = (int)problem[0].size();
  int height = (int)problem.size();

  FORX(width) {
    bool allHash = true;
    FORY(height) {
      if(problem[y][x] != '#') {
        allHash = false;
        break;
      }
    }
    if(allHash) {
      splitColumns.push_back(x);
    }
  }

  int sections = (int)splitColumns.size() - 1;
  FORI(sections) {
    Problem subProblem;
    for(int y = 0; y < height; y++) {
      subProblem.push_back(problem[y].substr(splitColumns[i], splitColumns[i + 1] - splitColumns[i] + 1));
    }
    //cout << "Sub-problem " << i << ":" << endl;
    //printProblem(subProblem);
    subProblems.push_back(subProblem);
  }
}

/*
  Robot on '@' on position (1,1).
  Shelter on 'S' on position (width-2, height-2).
  Find shortest path from robot to shelter.
*/
LL solveSingleRobot(const Problem &problem) {
  set<PI> seen, S;
  S.insert(PI(1, 1));
  for(int steps = 0; ; steps++) {
    set<PI> S2;
    FORIT(set<PI>, S) {
      PI p = *it;
      if(p == PI((int)problem[0].size()-2, (int)problem.size()-2))
        return steps;
      if(seen.find(p) != seen.end())
        continue;
      seen.insert(p);

      if(problem[p.YY+1][p.XX] != '#')
        S2.insert(PI(p.XX, p.YY+1));
      if(problem[p.YY-1][p.XX] != '#')
        S2.insert(PI(p.XX, p.YY-1));
      if(problem[p.YY][p.XX+1] != '#')
        S2.insert(PI(p.XX+1, p.YY));
      if(problem[p.YY][p.XX-1] != '#')
        S2.insert(PI(p.XX-1, p.YY));
    }
    S = S2;
  }
}

LL solvePart1(const vector<Problem> &subProblems) {
  LL result = 0;
  FORIT(vector<Problem>, subProblems) {
    result += solveSingleRobot(*it);
  }
  return result;
}

typedef vector<PI> VP;

VP moveUp(const VP &p, const vector<Problem> &subProblems) {
  VP result = p;
  FORUI(p.size()) {
    if(subProblems[i][p[i].YY-1][p[i].XX] != '#')
      result[i] = PI(p[i].XX, p[i].YY-1);
  }
  return result;
}

VP moveDown(const VP &p, const vector<Problem> &subProblems) {
  VP result = p;
  FORUI(p.size()) {
    if(subProblems[i][p[i].YY+1][p[i].XX] != '#')
      result[i] = PI(p[i].XX, p[i].YY+1);
  }
  return result;
}

VP moveLeft(const VP &p, const vector<Problem> &subProblems) {
  VP result = p;
  FORUI(p.size()) {
    if(subProblems[i][p[i].YY][p[i].XX-1] != '#')
      result[i] = PI(p[i].XX-1, p[i].YY);
  }
  return result;
}

VP moveRight(const VP &p, const vector<Problem> &subProblems) {
  VP result = p;
  FORUI(p.size()) {
    if(subProblems[i][p[i].YY][p[i].XX+1] != '#')
      result[i] = PI(p[i].XX+1, p[i].YY);
  }
  return result;
}

int costs[60][60][12];

int getCost(const VP &p) {
  int ret = 0;
  FORUI(p.size()) {
    ret += costs[p[i].YY][p[i].XX][i];
  }
  return ret;
}

/*
  Optimization:
   For each sub problem: Compute the cost of each position to reach the shelter.
   Only allow robots to move to positions reducing the overall cost.
*/
LL solvePart2(const vector<Problem> &subProblems, int diff, int maxSizeS) {
  int problems = (int)subProblems.size();
  int width = (int)subProblems[0][0].size();
  int height = (int)subProblems[0].size();

  // Reset costs:
  FORY(height) {
    FORX(width) {
      FORI(problems)
        costs[y][x][i] = -1;
    }
  }
  FORI(problems) {
    int x = (int)subProblems[i][0].size()-2;
    int y = (int)subProblems[i].size()-2;
    costs[y][x][i] = 0;
  }
  // Compute costs for each sub problem:

  FORI(problems) {
    const Problem &problem = subProblems[i];
    stack<PI> Q;
    Q.push(PI(width-2, height-2));
    while(!Q.empty()) {
      PI p = Q.top();
      Q.pop();
      int x = p.XX, y = p.YY;
      int c = costs[y][x][i];
      if(problem[y-1][x] != '#' && costs[y-1][x][i] == -1) {
        costs[y-1][x][i] = c+1;
        Q.push(PI(x, y-1));
      }
      if(problem[y+1][x] != '#' && costs[y+1][x][i] == -1) {
        costs[y+1][x][i] = c+1;
        Q.push(PI(x, y+1));
      }
      if(problem[y][x-1] != '#' && costs[y][x-1][i] == -1) {
        costs[y][x-1][i] = c+1;
        Q.push(PI(x-1, y));
      }
      if(problem[y][x+1] != '#' && costs[y][x+1][i] == -1) {
        costs[y][x+1][i] = c+1;
        Q.push(PI(x+1, y));
      }
    }
  }

  // Solve the problem using heuristics:
  set<VP> seen, S;
  VP p0;
  FORUI(subProblems.size())
    p0.push_back(PI(1, 1));
  S.insert(p0);

  for(int steps = 0; !S.empty(); steps++) {
    set<VP> S2;
    FORIT(set<VP>, S) {
      VP p = *it;
      // Check done:
      bool done = true;
      FORUI(p.size()) {
        if(p[i] != PI((int)width-2, (int)height-2)) {
          done = false;
          break;
        }
      }
      if(done) {
        //cout << " Problem result: " << steps << " for diff " << diff << " with maxSizeS " << maxSizeS << endl;
        return steps;
      }

      // Already seen checks:
      if(seen.find(p) != seen.end())
        continue;
      seen.insert(p);
      int costP = getCost(p);

      // Step:
      vector<VP> next;
      next.push_back(moveUp(p, subProblems));
      next.push_back(moveDown(p, subProblems));
      next.push_back(moveLeft(p, subProblems));
      next.push_back(moveRight(p, subProblems));

      FORUI(next.size()) {
        if(getCost(next[i]) <= costP + diff)
          S2.insert(next[i]); // Only reduce cost!
      }
    }

    // Limit the size of S2 to avoid excessive memory usage:
    // Keep only the ones with lowest cost:
    vector<pair<int, VP>> costPairs;
    FORIT(set<VP>, S2) {
      VP p = *it;
      costPairs.push_back(make_pair(getCost(p), p));
    }
    sort(costPairs.begin(), costPairs.end());
    S.clear();
    FORI(min(maxSizeS, (int)costPairs.size()))
      S.insert(costPairs[i].second);
  }
  return -1;
}

bool readProblem(Problem &problem) {
  problem.clear();
  string s;
  while(getline(cin, s)) {
    if(s.empty())
      break;
    problem.push_back(s);
  }
  return !problem.empty();
}

int main() {
  LL answer1 = 1, answer2 = 1;
  int cnt = 1;

  Problem problem;
  while(readProblem(problem)) {
    vector<Problem> subProblems;
    splitProblem(problem, subProblems);

    answer1 *= solvePart1(subProblems);

    cout << "Problem " << cnt << endl;
    LL best = 1000;
    for(int diff = -2; diff <= 10; diff++) {
      LL oldBest = best;
      for(int maxSizeS = 10000; maxSizeS <= 1000000; maxSizeS *= 10) {
        LL attempt = solvePart2(subProblems, diff, maxSizeS);
        if(attempt == -1) {
          //cout << "  No solution found for diff " << diff << " with maxSizeS " << maxSizeS << endl;
          continue;
        }

        if(attempt < best) {
          cout << "  Improvement found for diff " << diff << " with maxSizeS " << maxSizeS << ": " << attempt << endl;
          best = attempt;
        }

        if(best == oldBest) {
          break;
        }
        oldBest = best;
      }
    }
    cout << " Best result for problem " << cnt << ": " << best << endl;
    answer2 *= best;
    cnt++;
  }

  cout << "Answer 1: " << answer1 << endl;
  cout << "Answer 2: " << answer2 << endl;
}
