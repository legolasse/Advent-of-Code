bool check(const string &s1, int len) {
  string s2 = s1;
  for(unsigned int i = 1; i < s2.size(); i++) {
    int p1 = i % len, p2 = i;
    char c1 = s2[p1], c2 = s2[p2];
    if(!(c1 == c2 || c1 == '?' || c2 == '?')) {
      return false;
    }
    if(c1 == '?')
      s2[p1] = c2;
  }
  cout << " All OK " << s1 << " -> " << s2 << " for length " << len << endl;
  return true;
}

int main() {
  LL answer1 = 0, answer2 = 0;

  // Part 1:
  string s;
  stringstream ss;
  while(cin >> s) {
    cout << "Checking " << s << endl;
    for(int len = 1; len <= (int)s.size(); len++) {
      if(check(s, len)) {
        answer1 += len;
        break;
      }
    }
    ss << s;
  }

  // Part 2:
  ss >> s;
  for(int len = 1; len <= (int)s.size(); len++) {
    if(check(s, len)) {
      answer2 = len;
      break;
    }
  }

  cout << "Answer 1: " << answer1 << endl;
  cout << "Answer 2: " << answer2 << endl;
}
