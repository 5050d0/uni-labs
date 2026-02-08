#include <string.h>

char check_word(char *word) {

  if ((strlen(word) > 20) || (strlen(word) < 1))
    return 1;
  if (strchr(word, '\t') != NULL)
    return 1;
  return 0;
}
char check_meaning(char *word) {
  if (strchr(word, '\t') != NULL)
    return 1;
  return 0;
}
