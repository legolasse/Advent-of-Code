string encode(string seed, LL start, LL length) {
  string pw = seed;
  LL N = 1;
  while(pw.length() < start + length) {
    string toAppend = pw.substr(N-1, N);
    reverse(toAppend.begin(), toAppend.end());
    pw += toAppend;
    N++;
  }
  return pw.substr(start-1, length);
}

string seedBedEncode(string seed, LL start, LL length) {
  string seedBed = seed;
  LL maxSeedBedLength = 4 * (sqrt(start + length) + length); // TODO: Find tighter bound, but this works for now...

  cout << endl << "Seed bed encoding " << seed << " from " << start << " length " << length << endl;
  cout << "Max seed bed length: " << maxSeedBedLength << " from " << start + length << endl;

  LL pwLength = seedBed.size();
  LL N = 1;
  while(true) {
    if(seedBed.size() <= N+N)
      return "ERROR: Seed bed not big enough for iteration " + to_string(N);

    // Update seed bed only for a while, as string operations are expensive:
    if(seedBed.size() < maxSeedBedLength) {
      string toAppend = seedBed.substr(N-1, N);
      reverse(toAppend.begin(), toAppend.end());
      seedBed += toAppend;
    }

    // Check if done:
    if(pwLength + N >= start + length) {
      string lastToAppend = seedBed.substr(N-2, N-1);
      reverse(lastToAppend.begin(), lastToAppend.end());

      string toAppend = seedBed.substr(N-1, N);
      reverse(toAppend.begin(), toAppend.end());

      // Find answer in toAppend:
      // Add lastToAppend to append in case of crossing segment boundary:
      toAppend = lastToAppend + toAppend;
      LL offsetInToAppend = start - pwLength - 1 + lastToAppend.size();

      return toAppend.substr(offsetInToAppend, length);
    }

    pwLength += N;
    N++;
  }
}

int main() {
  // Read input:
  string seed, ignore;
  LL start, length;
  cin >> ignore >> seed >> ignore >> ignore >> start >> ignore >> ignore >> length;

  cout << "Answer 1: " << encode(seed, start, length) << endl;
  string answer1_1 = seedBedEncode(seed, start, length);
  cout << "Answer 1 using part 2 algorithm: " << answer1_1 << endl;
  string answer2 = seedBedEncode(seed, start+100000000000000, length);
  cout << "Answer 2: " << answer2 << endl;
}
