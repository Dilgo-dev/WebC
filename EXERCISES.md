# HTTP Server en C — Parcours d'apprentissage

## Etape 1 — Comprendre les sockets TCP

Avant HTTP, il faut comprendre TCP. HTTP n'est qu'un protocole **texte** au-dessus de TCP.

**Objectif** : Ecrire un programme C qui :
1. Cree un socket TCP (`socket()`)
2. Le lie a un port, par exemple `4242` (`bind()`)
3. Ecoute les connexions (`listen()`)
4. Accepte une connexion (`accept()`)
5. Lit les donnees recues et les affiche dans le terminal (`read()` / `recv()`)
6. Ferme la connexion (`close()`)

**Indices :**
- Les headers a explorer : `<sys/socket.h>`, `<netinet/in.h>`, `<unistd.h>`
- La structure `struct sockaddr_in` est ton amie pour configurer l'adresse/port
- `htons()` convertit le port en network byte order
- Utilise `man <fonction>` dans ton terminal pour lire la doc de chaque fonction

**Questions a te poser :**
- Que contient exactement le texte recu par ton socket quand curl envoie une requete ?
- Quelle est la premiere ligne ? Que representent les lignes suivantes ?
- Que se passe-t-il si tu te connectes avec un navigateur plutot que curl ?

### Compilation

Compile avec :
```
cc -Wall -Wextra -Werror -o server server.c
```

---

### Validation de l'etape 1

Lance ton programme, puis dans un **autre terminal** execute :

```
curl -v http://localhost:4242
```

**L'etape est validee si :**
1. Ton programme affiche dans le terminal quelque chose qui **commence par** `GET / HTTP/1.1` suivi de plusieurs lignes de headers
2. `curl` se connecte sans erreur de connexion (il peut afficher une erreur HTTP comme "empty reply", c'est normal a cette etape puisqu'on n'envoie pas encore de reponse)
3. Ton programme ne crash pas

**Bonus :** essaie aussi avec `curl -v http://localhost:4242/hello` et observe ce qui change dans la premiere ligne.

---

## Etape 2 — Envoyer une reponse HTTP valide

**Objectif** : Modifier ton programme pour **repondre** au client avec une reponse HTTP valide, de sorte que `curl` et un navigateur affichent "Hello, World!".

**Indices :**
- Une reponse HTTP minimale a ce format :
  ```
  HTTP/1.1 200 OK\r\n
  Content-Type: text/html\r\n
  Content-Length: <taille du body>\r\n
  \r\n
  <body>
  ```
- `\r\n` (CRLF) est **obligatoire**, pas juste `\n`
- La ligne vide (`\r\n\r\n`) separe les headers du body
- Utilise `write()` ou `send()` pour envoyer la reponse

**Questions a te poser :**
- Que se passe-t-il si tu oublies `Content-Length` ?
- Que se passe-t-il si tu mets `\n` au lieu de `\r\n` ?
- Pourquoi faut-il une ligne vide entre les headers et le body ?

---

## Etape 3 — Parser la requete HTTP

**Objectif** : Extraire de la requete recue :
1. La **methode** (GET, POST, etc.)
2. Le **path** (`/`, `/about`, `/api/users`)
3. La **version** HTTP
4. Les **headers** (au moins `Host` et `Content-Type`)

**Indices :**
- La premiere ligne est la "request line" : `METHOD PATH VERSION`
- Chaque header suit le format `Nom: Valeur\r\n`
- `strtok()`, `strstr()`, `sscanf()` ou du parsing manuel caractere par caractere — a toi de choisir
- Stocke le resultat dans une `struct` que tu definis toi-meme

**Questions a te poser :**
- Comment sais-tu que tu as fini de lire tous les headers ?
- Qu'est-ce qui distingue une requete GET d'une requete POST en termes de contenu ?

---

## Etape 4 — Le routing

**Objectif** : En fonction du path parse, renvoyer des reponses differentes :
- `GET /` -> "Welcome Home"
- `GET /about` -> "About Page"
- `GET /anything-else` -> reponse `404 Not Found`

**Indices :**
- C'est du simple `strcmp()` sur le path
- Pense a separer la logique de routing dans une fonction dediee
- Commence a reflechir a comment tu structurerais ca pour que ce soit extensible (c'est exactement ce que fait Express avec `app.get("/path", handler)`)

**Questions a te poser :**
- Comment Express fait-il pour associer un path a un handler ?
- Pourrais-tu utiliser un tableau de structs `{method, path, function_pointer}` pour simuler un router ?

---

## Etape 5 — Servir des fichiers statiques

**Objectif** : Si le path correspond a un fichier existant dans un dossier `./public/`, lire ce fichier et l'envoyer comme reponse.

**Indices :**
- `fopen()`, `fread()`, `fstat()` pour lire un fichier et connaitre sa taille
- Le `Content-Type` doit correspondre au type de fichier (`.html` -> `text/html`, `.css` -> `text/css`, `.js` -> `application/javascript`)
- Attention a la securite : que se passe-t-il si le client demande `GET /../../../etc/passwd` ?

**Questions a te poser :**
- Comment `express.static()` gere-t-il ce meme probleme ?
- Comment determiner le bon `Content-Type` a partir de l'extension ?

---

## Etape 6 — Gerer plusieurs clients (concurrence)

Actuellement ton serveur ne gere qu'un client a la fois. Le suivant doit attendre.

**Objectif** : Faire en sorte que ton serveur puisse gerer **plusieurs connexions simultanement**.

**Trois approches a explorer (choisis-en au moins une) :**
1. **`fork()`** — un processus fils par connexion (le plus simple)
2. **`select()` / `poll()`** — multiplexage I/O dans un seul thread (c'est ce que fait Node.js avec libuv/epoll)
3. **`pthread_create()`** — un thread par connexion

**Questions a te poser :**
- Quelle approche utilise Node.js ? Pourquoi ?
- Quels sont les avantages/inconvenients de chaque approche ?
- Pourquoi dit-on que Node.js est "single-threaded" alors qu'il gere des milliers de connexions ?

---

## Etape 7 — Gerer le body POST (bonus)

**Objectif** : Recevoir une requete POST avec un body JSON, le parser, et repondre en consequence.

**Indices :**
- Le header `Content-Length` te dit combien d'octets lire apres les headers
- Le body arrive apres le `\r\n\r\n` final des headers
- Pour parser du JSON en C, tu peux soit le faire a la main (basique), soit utiliser une lib comme `cJSON`
- Teste avec : `curl -X POST -H "Content-Type: application/json" -d '{"name":"Ben"}' http://localhost:4242/api/user`

---

## Recap — Ce que tu comprendras a la fin

| Concept C | Equivalent Node.js/Express |
|---|---|
| `socket()` + `bind()` + `listen()` | `http.createServer()` |
| `accept()` + `read()` | le callback `(req, res)` |
| `write()` la reponse | `res.send()` / `res.end()` |
| Parser la request line | `req.method`, `req.url` |
| `strcmp()` sur le path | `app.get("/path", handler)` |
| Lire un fichier et l'envoyer | `express.static()` |
| `select()` / `poll()` | La boucle evenementielle de libuv |
