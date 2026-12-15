# Demo Script (about 7 minutes)

Run from the project folder in the Ubuntu terminal.

## 1. Clean start (30 s)
~~~bash
./scripts/reset.sh --yes
./scripts/status.sh
~~~
Say: nothing is running, the network and volume do not exist.

## 2. Start the system (1 min)
~~~bash
./scripts/start.sh
./scripts/status.sh
~~~
Say: the script creates the private network and the named volume, starts PostgreSQL, waits with `pg_isready` over TCP, builds my C++ image and runs the app container.

## 3. Idempotence (30 s)
~~~bash
./scripts/start.sh
~~~
Say: it can run again without errors, because each step checks what already exists.

## 4. CRUD cycle (2 min)
~~~bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis list
./sis delete --id 1001
./sis list
~~~

## 5. Error handling (1 min)
~~~bash
./sis add --id 1002 --name Ayse --surname Demir --dept EEE --email ayse@school.edu
./sis add --id 1002 --name Bob --surname X --dept CSE --email bob@school.edu
./sis add --id 1003 --name Bob --surname X --dept CSE --email not-an-email
./sis delete --id 9999
~~~
Say: duplicates and invalid input are rejected, transactions roll back, and the program returns exit codes 1 or 2.

## 6. Persistence (1 min)
~~~bash
./scripts/stop.sh
./scripts/status.sh
./scripts/start.sh
./sis list
~~~
Say: containers and network are gone, but the volume stayed, so Ayse is still there.

## 7. Tests and CI (1 min)
~~~bash
./tests/integration.sh
~~~
Show the green GitHub Actions run, the Docker Hub page and the project board.

## 8. Cleanup
~~~bash
./scripts/reset.sh --yes
~~~

## If something goes wrong
- Docker not running: `sudo service docker start`
- Stuck state: `./scripts/reset.sh --yes` then `./scripts/start.sh`
- Prepare by running the whole script once before the presentation, because the first build takes minutes
