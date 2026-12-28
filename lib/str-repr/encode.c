/*
 * Copyright (c) 2015 Balabit
 * Copyright (c) 2015 Balázs Scheidler
 * Copyright (c) 2026 Manoj Kumar <manoj7ar@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * As an additional exemption you are allowed to compile & link against the
 * OpenSSL libraries as published by the OpenSSL project. See the file
 * COPYING for details.
 *
 */
#include "str-repr/encode.h"
#include "utf8utils.h"
#include <string.h>

static gboolean
_str_contains_unquoted_special(const gchar *str, gsize str_len, const gchar *forbidden_chars)
{
  gsize forbidden_len = forbidden_chars ? strlen(forbidden_chars) : 0;

  for (gsize i = 0; i < str_len; i++)
    {
      gchar c = str[i];

      if (c == 0 || c == ' ' || c == '\\' || c == '\b' || c == '\f' ||
          c == '\n' || c == '\r' || c == '\t')
        return TRUE;
      if (forbidden_len && memchr(forbidden_chars, c, forbidden_len))
        return TRUE;
    }
  return FALSE;
}

void
str_repr_encode_append(GString *escaped_string, const gchar *str, gssize str_len, const gchar *forbidden_chars)
{
  const gchar *apostrophe, *quote;

  if (str_len < 0)
    str_len = strlen(str);

  if (str_len == 0)
    {
      g_string_append_len(escaped_string, "\"\"", 2);
      return;
    }

  apostrophe = memchr(str, '\'', str_len);
  quote = memchr(str, '"', str_len);

  if (!apostrophe && !quote)
    {
      if (!_str_contains_unquoted_special(str, str_len, forbidden_chars))
        {
          g_string_append_len(escaped_string, str, str_len);
          return;
        }
    }

  if (!apostrophe && quote)
    {
      g_string_append_c(escaped_string, '\'');
      append_unsafe_utf8_as_escaped_binary(escaped_string, str, str_len, 0);
      g_string_append_c(escaped_string, '\'');
    }
  else if (!quote && apostrophe)
    {
      g_string_append_c(escaped_string, '"');
      append_unsafe_utf8_as_escaped_binary(escaped_string, str, str_len, 0);
      g_string_append_c(escaped_string, '"');
    }
  else
    {
      g_string_append_c(escaped_string, '"');
      append_unsafe_utf8_as_escaped_binary(escaped_string, str, str_len, AUTF8_UNSAFE_QUOTE);
      g_string_append_c(escaped_string, '"');
    }
}

void
str_repr_encode(GString *escaped_string, const gchar *str, gssize str_len, const gchar *forbidden_chars)
{
  g_string_truncate(escaped_string, 0);
  str_repr_encode_append(escaped_string, str, str_len, forbidden_chars);
}
