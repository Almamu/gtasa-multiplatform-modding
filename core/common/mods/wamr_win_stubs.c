/* WAMR's Windows platform initialises Winsock for its socket API
 * (win_socket.c). gtasamf builds neither sockets nor WASI, and the core must
 * not pull ws2_32.dll into the game (spec 006, research R1, constitution VII):
 * these stand in for win_socket.c's two start-up functions. */
int init_winsock(void) { return 0; }
void deinit_winsock(void) {}
