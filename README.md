# C-web-crawler

> **Update:** This project was later revamped after improving my C skills — reorganized into clean modules (`web`, `parse`, `crawl`, `stack`, `queue`), switched from recursion to iterative DFS/BFS, and fixed memory leaks.

#### Build & Usage:
```bash
make
./crawler <URL> <links_wanted> <mode: 1=DFS | 2=BFS> <depth>
```
Example:
```bash
./crawler https://cs50.harvard.edu/x/ 50 1 2
```
For sanitizer debug build: `make debug` | To clean: `make clean`

#### video url:
https://youtu.be/r2ffs7HexSM

#### Description:
this is my web crawler with C language. -if it needs any improvement please tell me-
the work of the crawler was on several stages:
    1- making the web request, and i did that with the help of libcurl library from a youtube toturial
    2- parsing the html, this step was the longest, but thank god i build it after analyzing some web crawler and reading from the documentation
    3- the recursion part, it was also hard because when i first created the parser i wasn't storing the urls and links so here was a big issue with testing and memory problems
    4- to check weather they are duplicated or not i created some big functions but they all didn't work then i created the small function whcih it worked
    5- dealing with hrefs that they don't start with http/https | it was easy here but the problem were to use the libxml function and data structure which i didn't do that from the beginning but after some documintation reading i managed to make the function

why did i made the web crawler ?
    well since i was a kid i loved google and how it worked and my dream were to build a web called "SearchAT" which is a uniqeu search enginge, so i was reading about how search enginge works and some of their feutures and crawling was one of the option so i say it'll be cool doing it in C, so i can improve my C skills and do something that i want and will help me in the future.

i'm not satisfied for how much it took me to do this but no problem at least i did it ;>

the project i guess took me 7-8 days of working time, with an average of 8-11 hours/day
it wasn't easy to make
thanks CS50x for the Journey!


--------
incase requerments.txt didn't got uploaded this what you need to run this program

sudo apt-install libcurl4-openssl-dev
sudo apt-install libxml2

to compile it you need to use this command line " gcc filename.c -lcurl -I/usr/include/libxml2 -lxml2 -o filename"


```
      ______________
     /              \
    |    Webcrawl    |
     \______________/
        \   ||   /
         \  ||  /
          \ || /
           \||/
           /||\
          / || \
         /  ||  \
        /   ||   \
       /    ||    \
      /     ||     \
     /      ||      \
    /       ||       \
   /        ||        \
  /         ||         \
 /__________||__________\
    Powered by C Code
```

      ________                     _               _
     /  _____/   Webcrawl        | |             | |
    /   \  ___  __ _ _ __   __ _ | |__   __ _  __| |
    \    \_\  \/ _` | '_ \ / _` || '_ \ / _` |/ _` |
     \______  / (_| | | | | (_| || |_) | (_| | (_| |
            \/ \__,_|_| |_|\__,_||_.__/ \__,_|\__,_|
            Powered by C + libcurl + libxml2
+--------------------------------------------------+
|  Crawl. Parse. Index. Repeat.                    |
|  Robust recursion & URL deduplication.           |
|  Handles http/https and relative hrefs.          |
+--------------------------------------------------+
