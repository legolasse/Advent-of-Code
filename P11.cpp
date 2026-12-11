struct Operation {
  bool plus;
  LL operand;
  bool hasCondition;
  bool accLessThan;
  LL conditionOperand;
};

int main() {
  LL answer1 = 0, answer2 = 0;

  vector<Operation> operations;

  LL acc = 2026; // Initial item number
  string s, line, ignore;
  while(getline(cin, line)) {
    if(line.empty())
      break;
    stringstream ss; ss << line;
    ss >> ignore >> ignore >> s;
    Operation op;
    if(s == "acc") {
      // acc = acc + XXX
      op.plus = true;
      ss >> ignore >> op.operand;
    }
    else {
      // acc = XXX - acc
      op.plus = false;
      op.operand = stoll(s);
      ss >> ignore >> ignore;
    }
    // Check if there is also a condition:
    op.hasCondition = false;
    if(ss >> ignore >> ignore >> s >> op.conditionOperand) {
      op.hasCondition = true;
      op.accLessThan = s == "<";
    }
    operations.push_back(op);

    // Part 1: Just do it:
    if(op.plus) {
      if(op.hasCondition) {
        if(op.accLessThan) {
          if(acc < op.conditionOperand)
            acc += op.operand;
        }
        else {
          if(acc > op.conditionOperand)
            acc += op.operand;
        }
      }
      else {
        acc += op.operand;
      }
    }
    else {
      if(op.hasCondition) {
        if(op.accLessThan) {
          if(acc < op.conditionOperand)
            acc = op.operand - acc;
        }
        else {
          if(acc > op.conditionOperand)
            acc = op.operand - acc;
        }
      }
      else {
        acc = op.operand - acc;
      }
    }
  }
  answer1 = acc;

  // Part 2: Find all inputs that result in 2026 using intervals
  vector<PLL> V; // V contains intervals of possible values
  V.push_back(PLL(2026,2026)); // In the end we only accept 2026

  // Trace back over operations:
  FORUI(operations.size()) {
    const Operation &op = operations[operations.size() - 1 - i];

    vector<PLL> V2;
    FORIT2(vector<PLL>, V) {
      PLL to = *it2;
      PLL from1 = to, from2;
      if(op.plus) {
        from2 = PLL(to.first - op.operand, to.second - op.operand); // acc = acc + val, so acc must have been acc - val
      }
      else {
        from2 = PLL(op.operand - to.second, op.operand - to.first); // acc = val - acc, so acc must have been val - acc
      }

      if(!op.hasCondition) {
        V2.push_back(from2); // No condition, so just transform full interval
      }
      else {
        // Handle from1: The part that does not fulfill condition should flow through:
        if(op.accLessThan) { // Such as "if acc < XXX": Values above will flow through:
          if(from1.second >= op.conditionOperand) {
            PLL toAdd = PLL(MAX(from1.first, op.conditionOperand), from1.second);
            V2.push_back(toAdd);
          }
        }
        else { // "if acc > XXX": Values below will flow through:
          if(from1.first <= op.conditionOperand) {
            PLL toAdd = PLL(from1.first, MIN(from1.second, op.conditionOperand));
            V2.push_back(toAdd);
          }
        }

        // Handle from2:
        LL splitPoint = op.conditionOperand;
        if(op.accLessThan) {
          // Values below splitPoint will flow through:
          if(from2.first < splitPoint) {
            PLL toAdd = PLL(from2.first, MIN(from2.second, splitPoint - 1));
            V2.push_back(toAdd);
          }
        } else {
          // Values above splitPoint will flow through:
          if(from2.second > splitPoint) {
            PLL toAdd = PLL(MAX(from2.first, splitPoint + 1), from2.second);
            V2.push_back(toAdd);
          }
        }
      }
    }

    // Merge overlapping intervals in V2 to keep it minimal
    sort(V2.begin(), V2.end());
    V.clear();
    FORIT(vector<PLL>, V2) {
      const PLL &I = *it;
      if(V.empty() || V.back().second < I.first-1) {
        V.push_back(I);
      } else {
        V.back().second = MAX(V.back().second, I.second);
      }
    }

    /*cout << " Number of intervals now: " << V.size() << endl;
    FORIT(vector<PLL>, V) {
      if(it->first == it->second)
        cout << "  [" << it->first << "]" << endl;
      else
        cout << "  [" << it->first << ";" << it->second << "] -> " << it->second - it->first + 1 << endl;
    }
    */ 
  }

  FORIT(vector<PLL>, V)
    answer2 += it->second - it->first + 1;

  cout << "Answer 1: " << answer1 << endl;
  cout << "Answer 2: " << answer2 << endl;
}
