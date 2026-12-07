#include <string_view>

extern "C" int RunKytyMirrorWindowsTest(int mode);

int main(int argc, char** argv) {
	if (argc == 1) return RunKytyMirrorWindowsTest(0);
	if (argc == 2 && std::string_view(argv[1]) == "sparse-import") return RunKytyMirrorWindowsTest(1);
	if (argc == 2 && std::string_view(argv[1]) == "refreshable-holes") return RunKytyMirrorWindowsTest(2);
	if (argc == 2 && std::string_view(argv[1]) == "gaps-follow-imports") return RunKytyMirrorWindowsTest(3);
	if (argc == 2 && std::string_view(argv[1]) == "heap-limit") return RunKytyMirrorWindowsTest(4);
	return 2;
}
