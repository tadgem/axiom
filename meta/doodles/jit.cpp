#include <cstring>
#include <iostream>
#include <sys/mman.h>

int main(int argc, char** argv)
{
	constexpr size_t size = 8ull * 1024 * 1024;
	void*            mem  = mmap(NULL, /* let kernel pick address */
	                             size, /* length in bytes */
	                             PROT_READ | PROT_WRITE | PROT_EXEC,
	                             MAP_PRIVATE | MAP_ANONYMOUS,
	                             -1, /* no file descriptor */
	                             0); /* offset ignored */
	if (mem == MAP_FAILED)
	{
		perror("mmap");
		return 1;
	}

	std::array<uint8_t, 6> data = {0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3};
	memcpy(mem, &data[0], sizeof(data));
	typedef int (*ret_one_func)();
	ret_one_func f = reinterpret_cast<ret_one_func>(mem);
	int          v = 0;
	v              = f();
	std::cout << "v was : " << v << std::endl;
	munmap(mem, size);
	return 0;
}
