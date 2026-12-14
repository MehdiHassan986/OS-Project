# OS Lab Web Simulator

Open `index.html` directly in a browser, or run a local static server:

```bat
cd web
python -m http.server 8080
```

Then open `http://localhost:8080`.

The web app contains interactive CPU scheduling, LRU paging, disk scheduling, Banker's algorithm, and synchronization demonstrations. It does not execute native `.exe` files and therefore avoids Windows Application Control restrictions.
