int main() {
  int answer1 = 0, answer2 = 1;

  // Part 1:
  string colors = "roygbv";
  map<char,int> positions;
  FORI(6)
    positions[colors[i]] = i;

  string s; cin >> s;
  FORUI(s.size()) {
    char c = s[i];
    int from = answer1 % 6;
    int to = positions[c];
    int diff = to - from;
    if(diff <= 0)
      diff+=6;
    answer1+= diff;
  }

  // Part 2:
  MII cnt;
  FORUI(s.size()) {
    cnt[positions[s[i]]]++;
  }
  FORI(6) {
    if(cnt[i] == 0)
      cout << "ASSUMPTION INCORRECT!" << endl;
    answer2+=6 * cnt[i] - 1;
  }

  cout << "Answer 1: " << answer1 << endl;
  cout << "Answer 2: " << answer2 << endl;
}
