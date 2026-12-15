#include "instream.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//TODO: FREE CALLOC
int read_file(const char *path, char **buffer)
{
	FILE *fp = fopen(path, "r");
	size_t file_size = 0;

	if (!path || !buffer)
		return -EINVAL;

	int ret = get_file_size(path, &file_size);
	if (ret < 0) {
		return ret;
	}

	*buffer = calloc(file_size + 1, 1);
	if (!*buffer) {
		return -ENOMEM;
	}

	fread(*buffer, 1, file_size, fp);
	fclose(fp);

	return 0;
}

int get_file_size(const char *path, size_t *size)
{
	if (!path || !size) {
		return -EINVAL;
	}

	struct stat baff = {};
	if (stat(path, &baff))
		return -ENOENT;

	*size = baff.st_size;
	return 0;
}
