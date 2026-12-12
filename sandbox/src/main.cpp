#include "SandboxApplication.h"

int main(int argc, char *argv[])
{
	try
	{
		SandboxApplication app;
		app.run();
	}
	catch (const std::exception &e)
	{
		std::cerr << e.what() << std::endl;
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}