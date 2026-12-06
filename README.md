

https://github.com/user-attachments/assets/3ba359d5-f97e-43a8-9f09-99e486f90f6c



```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSDL_SHARED=OFF -DSDL_STATIC=ON
```

```
find ../src/* | entr -rs 'clear && make && ./Debug/px'
```
