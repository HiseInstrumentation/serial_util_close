/**
 * Copyright, 2026 Hise Scientific Instrumentation, LLC
 * Released under GPL3 license.
 * Written with ChatGPT
 *
 * Purpose:
 * To open and close a serial connection.
 *
 */

#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <cstring>
#include <errno.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <serial_device>\n";
        std::cerr << "Example: " << argv[0] << " /dev/ttyUSB0\n";
        return 1;
    }

    const char* portName = argv[1];

    // Open serial port
    int serialPort = open(portName, O_RDWR | O_NOCTTY | O_NDELAY);
    if (serialPort < 0) {
        std::cerr << "Error opening " << portName << ": "
                  << strerror(errno) << std::endl;
        return 1;
    }

    // Clear O_NDELAY flag (make blocking)
    fcntl(serialPort, F_SETFL, 0);

    struct termios tty;
    memset(&tty, 0, sizeof tty);

    if (tcgetattr(serialPort, &tty) != 0) {
        std::cerr << "Error getting port attributes: "
                  << strerror(errno) << std::endl;
        close(serialPort);
        return 1;
    }

    // Set baud rate
    cfsetispeed(&tty, B115200);
    cfsetospeed(&tty, B115200);

    // 8N1 mode
    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    tty.c_cflag |= CREAD | CLOCAL;

    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_oflag &= ~OPOST;

    tty.c_cc[VMIN]  = 0;
    tty.c_cc[VTIME] = 10;  // 1 second timeout

    if (tcsetattr(serialPort, TCSANOW, &tty) != 0) {
        std::cerr << "Error setting port attributes: "
                  << strerror(errno) << std::endl;
        close(serialPort);
        return 1;
    }

    std::cout << "Connected to " << portName << std::endl;

    close(serialPort);
    return 0;
}
