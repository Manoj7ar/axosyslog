`str-repr`: honour the given length when encoding values

`str_repr_encode()` no longer reads past a length-bounded string that is not NUL terminated.
