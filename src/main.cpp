#include "core/Application.h"

int main()
{
	try
	{
		std::filesystem::current_path(PROJECT_SRC_DIR);   // must stay BEFORE Application app;
		Application app;
		app.run();
	}
	catch (const std::exception &e)
	{
		std::cerr << e.what() << std::endl;
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}