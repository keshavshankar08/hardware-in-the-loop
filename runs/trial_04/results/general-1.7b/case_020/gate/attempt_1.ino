void stop() {
  servo1.write(servo1.read()); // Hold at current position
}