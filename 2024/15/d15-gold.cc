#include <unistd.h> // for read()

#include <array>

#include <fmt/format.h>
// #include <fmt/ranges.h> // for DumpTable

#include <signal.h>

#define DebugBreak() (raise(SIGTRAP))
#define DumpTable()                                                                      \
  ({                                                                                     \
    for (size_t i_ = 0; i_ < n; i_++) {                                                  \
      fmt::println("{}", std::string_view(table[i_]));                                   \
    }                                                                                    \
  })

constexpr size_t maxn = 101;

size_t n;
std::array<std::array<char, maxn>, maxn> table;
std::pair<size_t, size_t> at;

ssize_t j_offset, i_offset;

// true if ok to move, false if hit barrier
bool move_horiz(std::pair<size_t, size_t> loc)
{
  decltype(loc) new_loc = { loc.first, loc.second + j_offset };
  char& cref = table[loc.first][loc.second];
  const char c = cref;
  switch (c) {
  case '.':
    return true;
  case '#':
    return false;
  case '@':
  case '[':
  case ']': {
    bool move = move_horiz(new_loc);
    if (move) {
      cref = '.';
      table[new_loc.first][new_loc.second] = c;
      if (c == '@')
        at = new_loc;
    }
    return move;
  }
  default:
    DebugBreak();
  }
  DebugBreak();
  __builtin_unreachable();
  return false;
}

bool can_move_vert(std::pair<size_t, size_t> loc)
{
  decltype(loc) new_loc = { loc.first + i_offset, loc.second };
  char& cref = table[loc.first][loc.second];
  const char c = cref;

  switch (c) {
  case '.':
    return true;
  case '#':
    return false;
  case '@': {
    return can_move_vert(new_loc);
  }
  case '[': {
    if (table[new_loc.first][new_loc.second] == '[') {
      return can_move_vert(new_loc);
    } else if (table[new_loc.first][new_loc.second] == ']') {
      bool move_left = can_move_vert({ loc.first + i_offset, loc.second - 1 });
      bool move_right = can_move_vert({ loc.first + i_offset, loc.second + 1 });
      return move_left && move_right;
    } else if (table[new_loc.first][new_loc.second] == '.') {
      // is the look ahead's pair also ok?
      return can_move_vert({ new_loc.first, new_loc.second + 1 });
      ;
    }
    return false;
  }
    DebugBreak();
    break;
  case ']': {
    // delegate
    bool move = can_move_vert({ loc.first, loc.second - 1 });
    return move;
  }
  default:
    DebugBreak();
  }

  DebugBreak();
  __builtin_unreachable();
}

void make_move_vert(std::pair<size_t, size_t> loc)
{
  decltype(loc) new_loc = { loc.first + i_offset, loc.second };
  const char c = table[loc.first][loc.second];

  auto move_me_box_up = [&] {
      table[new_loc.first][new_loc.second] = '[';
      table[new_loc.first][new_loc.second + 1] = ']';
      table[loc.first][loc.second] = '.';
      table[loc.first][loc.second + 1] = '.';
  };
  
  switch (c) {
  case '.':
    return;
  case '#':
    DebugBreak();
    __builtin_unreachable();
  case '@':
    make_move_vert(new_loc);
    table[new_loc.first][new_loc.second] = '@';
    table[loc.first][loc.second] = '.';
    at = new_loc;
    return;
  case '[':
    if (table[new_loc.first][new_loc.second] == '[') {
      make_move_vert(new_loc);
      move_me_box_up();
      return;
    } else if (table[new_loc.first][new_loc.second] == ']') {
      make_move_vert({ loc.first + i_offset, loc.second - 1 });
      make_move_vert({ loc.first + i_offset, loc.second + 1 });
      move_me_box_up();
      return;
    } else if (table[new_loc.first][new_loc.second] == '.') {
      // move look ahead's pair
      make_move_vert({ new_loc.first, new_loc.second + 1 });
      move_me_box_up();
      return;
    }
    DebugBreak();
    return;
  case ']':
    // delegate
    make_move_vert({ loc.first, loc.second - 1 });
    return;
  default:
    DebugBreak();
  }

  DebugBreak();
  __builtin_unreachable();
}

int main()
{
  static std::array<char, 16 * (1 << 10)> buf;

  // parsing input table
  char last_read = 0;
  ssize_t read_count;
  size_t i = 0, j = 0, k = 0;
  while ((read_count = read(0, buf.data(), buf.size())) > 0) {
    for (k = 0; k < (size_t)read_count; k++) {
      const char c = buf[k];

      if (c == '\n' && last_read == '\n')
        goto lbl_reading_done;
      last_read = c;
      if (c == '\n') {
        i++;
        j = 0;
        continue;
      }
      switch (c) {
      case '#':
        table[i][j] = '#';
        table[i][j + 1] = '#';
        break;
      case '@':
        at = { i, j };
        table[i][j] = '@';
        table[i][j + 1] = '.';
        break;
      case 'O':
        table[i][j] = '[';
        table[i][j + 1] = ']';
        break;
      case '.':
        table[i][j] = '.';
        table[i][j + 1] = '.';
        break;
      default:
        DebugBreak();
        return -1;
      }
      j += 2;
    }
  }
  DebugBreak();
  
lbl_reading_done:
  n = i;

  // DumpTable();
  k++;
  do {
    for (size_t idx_dir = k; idx_dir < (size_t)read_count; idx_dir++) {
      char c = buf[idx_dir];
      // fmt::println("{}", c);
      switch (c) {
      case '<':
      case '>': {
        j_offset = c == '<' ? -1 : 1;
        move_horiz(at);
      } break;
      case '\n':
        continue;
        break;
      case '^':
      case 'v': {
        i_offset = c == '^' ? -1 : 1;
        if (can_move_vert(at))
          make_move_vert(at);
      } break;
      default:
        DebugBreak();
      }
      // DumpTable();
    }

    k = 0;
  } while ((read_count = read(0, buf.data(), buf.size())) > 0);

  size_t gold = 0;
  for (i = 0; i < n; i++) {
    for (j = 0; j < 2 * n; j++) {
      if (table[i][j] == '[')
        gold += 100 * i + j;
    }
  }
  fmt::println("{}", gold);
}
