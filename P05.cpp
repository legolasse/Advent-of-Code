// Stolen from https://stackoverflow.com/questions/5361719/decimal-to-octal-in-c
int toOctal(int from) {
  int octalDigits = 0, tens = 1;

  while(from > 0) {
    octalDigits += (from % 8) * tens;
    from /= 8;
    tens *= 10;
  }

  return octalDigits;
}

int sw(int a, int from, int to) {
  stringstream ss; ss << a;
  string s; ss >> s;

  FORUI(s.size()) {
    if(s[i] == from + '0')
      s[i] = to + '0';
  }

  return stol(s);
}

int apply(PCI OP, int i) {
  int operand = OP.second;
  switch(OP.first) {
    case 'A':
      return i == 0 ? operand : 10 * i + operand;
    case '*':
      return i * operand;
    case '/':
      return i / operand;
    case 'O':
      return toOctal(i);
    case '0':
      return sw(i, 0, operand);
    case '1':
      return sw(i, 1, operand);
    default:
      cerr << "Unknown op '" << OP.first << "'" << endl;
  }
  return -1;
}

int safe_apply(PCI OP, int i) {
  int ret = apply(OP, i);
  if(ret > 9999)
    return i;
  return ret;
}

void run_round(set<int> &vals, vector<PCI> &ops) {
  set<int> vals2;
  FORIT(set<int>, vals) {
    FORIT2(vector<PCI>, ops) {
      vals2.insert(safe_apply(*it2, *it));
    }
  }
  vals = vals2;
}

int main() {
  int answer1 = 0, answer2 = 0;

  vector<PCI> ops;

  string x;
  while(cin >> x) {
    cout << "Op " << x << ": ";
    if(x == "[oct]")
      ops.push_back(PCI('O', 0));
    else if(x == "[bksp]")
      ops.push_back(PCI('/', 10));
    else if(x.size() == 3)
      ops.push_back(PCI('A', x[1]-(int)'0'));
    else if(x[1] == '*')
      ops.push_back(PCI('*', x[2]-(int)'0'));
    else if(x[1] == '/')
      ops.push_back(PCI('/', x[2]-(int)'0'));
    else if(x[3] == '>' && x[1] == '0')
      ops.push_back(PCI('0', x[4]-(int)'0'));
    else if(x[3] == '>' && x[1] == '1')
      ops.push_back(PCI('1', x[4]-(int)'0'));
    else {
      cerr << "Unknown Op!" << endl;
      return 2;
    }
    cout << ops.rbegin()->first << " " << ops.rbegin()->second << endl;
  }

  // Part 1:
  set<int> vals;
  vals.insert(0);

  FORI(3)
    run_round(vals, ops);

  FORIT(set<int>, vals)
    answer1 += *it;

  // Part 2:
  vals.clear();
  vals.insert(0);

  while(true) {
    int sizeBefore = vals.size();
    run_round(vals, ops);
    if(vals.size() == sizeBefore)
      break;
  }
  FORIT(set<int>, vals)
    answer2 += *it;

  cout << "Answer 1: " << answer1 << endl;
  cout << "Answer 2: " << answer2 << endl;
}
