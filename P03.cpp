int main() {
  LL answer1 = 0, answer2 = 0;
  string forest[150], s;

  int height = 0;
  int width = 0;
  while(getline(cin, s)) {
    if(s.empty())
      break;
    forest[height++] = s;
    width = MAX(width, forest[height-1].size());
  }
  cout << "Read forest " << width << " x " << height << endl;

  // Part 1:
  FORX(width) {
    FORY(height) {
      if(forest[y][x] != '#')
        continue;      
      for(int xx = x+1, yy = y+1; xx < width && yy < height; xx++, yy++) {
        if(forest[yy][x] == '#' && forest[y][xx] == '#' && forest[yy][xx] == '#')
          answer1++;
      }
    }
  }

  // Part 2:
  FORX(width) {
    FORY(height) {
      if(forest[y][x] != '#')
        continue;
      for(int dx = 1; x+dx < width; dx++) {
        for(int dy = 0; y+dy < height; dy++) {
          // Check 3 other trees:
          int xx, yy;

          xx = x + dx;
          yy = y + dy;
          if(xx < 0 || yy < 0 || xx >= width || yy >= height || forest[yy][xx] != '#')
            continue;

          xx = xx - dy;
          yy = yy + dx;
          if(xx < 0 || yy < 0 || xx >= width || yy >= height || forest[yy][xx] != '#')
            continue;

          xx = x - dy;
          yy = y + dx;
          if(xx < 0 || yy < 0 || xx >= width || yy >= height || forest[yy][xx] != '#')
            continue;

          answer2++;
        }
      }
    }
  }

  cout << "Answer 1: " << answer1 << endl;
  cout << "Answer 2: " << answer2 << endl;
}
