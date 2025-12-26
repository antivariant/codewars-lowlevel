long queueTime(std::vector<int> customers, int n) {
  std::vector<int> &q = customers;
  std::vector<int> till(n, 0); // tilss
  int tic = 0;                 // step
  int qv = 0;                  // position in queue
  while (true) {
    int intill = 0; // total in all tills
    // for each till
    for (int i = 0; i < n; i++) {
      // if till is empty pass next customer from queue
      if (till[i] == 0 && qv < (int)q.size()) {
        till[i] = q[qv++]; // qv'th custormer to i'th  till
      }
      intill += till[i];
      if (till[i] > 0) {
        till[i]--; // step till queue if anynone
      }
    }
    if (intill == 0) {
      return tic; // steps
    }
    tic++;
  }
}
