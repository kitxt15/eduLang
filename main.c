#include <stdio.h>
#include "instream.h"
int main()
{
	char *buffer = NULL;
	int ret = read_file("main.code", &buffer);
	if (ret < 0) {
		return ret;
	}
	printf("%s", buffer);
}
