namespace nr2003::core {
bool check_game_server_discovery_limits();
}

int main() {
    return nr2003::core::check_game_server_discovery_limits() ? 0 : 1;
}
