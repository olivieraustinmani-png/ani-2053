#include <cstdio>
namespace threading { struct NkEvent { int signal = 1; }; }
namespace input { struct NkEvent { int type = 2; }; }
using namespace threading;
using namespace input;
int main() {
#ifdef MONTRER_AMBIGUITE
    NkEvent ambigu; // Les deux déclarations sont candidates.
#endif
    threading::NkEvent signal;
    input::NkEvent event;
    std::printf("%d %d\n", signal.signal, event.type);
}
