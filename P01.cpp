int main() {
  LL answer1 = 1, answer2 = 1;

  // Find most common ID:
  MII cnt;
  vector<PI> sorted;

  int a;
  while(cin >> a)
    cnt[a]++;

  FORIT(MII, cnt)
    sorted.push_back(PI(-it->second, it->first));

  sort(sorted.begin(), sorted.end());
  FORI(3)
    answer1 *= sorted[i].second;

  sort(sorted.rbegin(), sorted.rend());
  FORI(3)
    answer2 *= sorted[i].second;

  cout << "Answer 1: " << answer1 << endl;
  cout << "Answer 2: " << answer2 << endl;
}
