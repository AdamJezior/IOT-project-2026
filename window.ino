void handle_safe_O() {
  analogWrite(E1W, 0);
  close_WIN(win_mem);
}
void handle_safe_C() {
  analogWrite(E1W, 0);
}

int handle_WIN(bool hums, bool temp, bool op, uint8_t window_deg) {
  uint8_t x = window_deg, memory = win_mem, dec;

  if (temp == true) {
    close_WIN(memory);
    return -memory;
  }
  if (hums == true) {
    dec = memory + x;
    if (dec > 25) {
      close_WIN(memory - 25);
      return -memory - 25;
    } else if (dec == 25) {
      open_WIN(dec);
      return dec;
    } else {
      open_WIN(x);
      return x;
    }
  }
  if (op == true) {
    if(memory>x){
      close_WIN(memory-x);
    return -(memory-x);
    }
    else if(memory<x){
      open_WIN(x-memory);
    return x-memory;
    }
    else{
    return 0;
    }

  }

  else {
    if(memory<x){
      open_WIN(x-memory);
    return (x-memory);
    }
    else if(memory>x){
      close_WIN(x-memory);
    return -(x-memory);
    }
    else{
    return 0;
    }
  }
}


void open_WIN(int x) {
  analogWrite(E1W, 200);
  for (int i = 0; i < x; i++) {
    delayMicroseconds(10000);
  }
  digitalWrite(E1W, 0);
}


void close_WIN(int x) {
  analogWrite(E1W, 200);
  for (int i = 0; i < x; i++) {
    delayMicroseconds(10000);
  }
  digitalWrite(E1W, 0);
}

void fan(int x, bool test) {
  uint8_t a;
  if (test == true) {
    a = x / 2;
  } else {
    a = x;
  }
  analogWrite(E2F, a);
  return;
}

void fan_off(){
  digitalWrite(E2F, LOW);
}