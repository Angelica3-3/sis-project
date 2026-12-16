# User Manual

All commands are run from the project folder after `./scripts/start.sh`. The `./sis` wrapper runs the CLI inside the application container.

## Commands

### add

~~~bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
~~~

All five options are required. Output: `Student 1001 added.`

### list

~~~bash
./sis list
~~~

Prints a table sorted by ID, or `No students found.`

### update

~~~bash
./sis update --id 1001 --email ali.yilmaz@school.edu
~~~

`--id` is required, plus at least one of `--name`, `--surname`, `--dept`, `--email`. The update runs in one transaction.

### delete

~~~bash
./sis delete --id 1001
~~~

### help

~~~bash
./sis help
~~~

## Validation rules

| Field | Rule |
|---|---|
| `--id` | Positive whole number, up to 9 digits |
| `--name`, `--surname` | Letters (including non-ASCII), space, hyphen, apostrophe, up to 50 characters, no leading space |
| `--dept` | 2 to 20 characters, letters, digits or hyphen |
| `--email` | Valid email format, up to 100 characters, must be unique |

The ID and the email must each be unique.

## Exit codes

| Code | Meaning |
|---|---|
| 0 | Success |
| 1 | Operation failed (invalid value, duplicate, student not found, database error) |
| 2 | Usage error (missing or unknown option or command) |

## Common errors

| Message | Cause |
|---|---|
| `A student with this ID or email already exists` | Duplicate ID or email |
| `invalid value for --email: ...` | Value failed validation |
| `student 9999 not found` | No student with that ID |
| `--id is required` | Missing option |

## Logs

Operations and errors are written to `/tmp/sis.log` inside the application container (override with the `SIS_LOG_FILE` environment variable):

~~~bash
docker exec sis-app cat /tmp/sis.log
~~~

## Managing the system

| Task | Command |
|---|---|
| Start everything | `./scripts/start.sh` |
| Show status | `./scripts/status.sh` |
| Stop (keep data) | `./scripts/stop.sh` |
| Delete everything including data | `./scripts/reset.sh` |
| Push image to Docker Hub | `./scripts/push.sh v1.0` |

## Data persistence

Student data lives in the Docker volume `sis-data`. It survives `stop.sh` and restarts. Only `reset.sh` deletes it.
