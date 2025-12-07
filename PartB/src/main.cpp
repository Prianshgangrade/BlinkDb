/**
 * @file main.cpp
 * @brief Entry point for the BlinkDB server.
 */

 #include "src/Integration/BlinkDBServer.hpp"

 /**
  * @brief Main function to start the BlinkDB server.
  *
  * This function initializes a BlinkDBServer instance on port 9001
  * and starts its event loop.
  *
  * @return 0 on successful execution.
  */
 int main() {
     BlinkDBServer server(9001); ///< Initialize BlinkDBServer on port 9001.
     server.run(); ///< Start the server event loop.
     return 0;
 }
 