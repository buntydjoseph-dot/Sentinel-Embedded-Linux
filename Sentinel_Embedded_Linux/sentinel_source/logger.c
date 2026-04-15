#include "logger.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

void log_message(const char *message)
{
int fd = open("sentinel.log",O_WRONLY | O_CREAT | O_APPEND, 0644);

if (fd == -1)
{
perror("failed to open log file");
return;
}

write(fd, message, strlen(message));
close(fd);
}
