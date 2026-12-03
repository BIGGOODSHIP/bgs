#include"facade.h"
#include"framework.h"
#if 0
int main() {
    try {
        media::VideoConverterFacade converter;
        converter.convert("input.mp4", "webm", "output.webm");
    } catch (const std::exception& error) {
        std::cerr << "conversion failed: " << error.what() << '\n';
        return 1;
    }
}
#endif