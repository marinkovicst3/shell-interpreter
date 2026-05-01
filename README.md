# Command Line Interpreter

A C++20 command line interpreter that supports standard shell features like pipes and I/O redirection, along with built-in commands and batch file execution.

## Key Features
* **Built-in commands:** `echo`, `wc`, `truncate`, `rm`, `time`, `date`, `prompt`, `head`, `tr`, `touch`, `batch`.
* **Pipelines:** Support for command piping to pass output between processes using `|` operator.
* **I/O Redirection:** Support for file redirection using input ( `<` ), output ( `>` ), and append ( `>>` ) operators.
* **Script Processing:** Run scripts from files with support for nested (recursive) execution.
* **Error Handling:** Full validation of commands before and during execution.

## Commands

| Command | Format | Description |
|---------|--------|-------------|
| `echo` | `echo [argument]` | Prints the provided text directly to the output |
| `wc` | `wc -opt [argument]` | Counts words (`-w`) or characters (`-c`) in the input |
| `truncate` | `truncate filename` | Wipes the content of an existing file without deleting it |
| `rm` | `rm filename` | Deletes the specified file from the system |
| `time` | `time` | Displays the current system time |
| `date` | `date` | Displays the current calendar date |
| `prompt` | `prompt "string"` | Changes the text of the command prompt |
| `head` | `head -nCOUNT [argument]` | Outputs the first N lines of a file or stream |
| `tr` | `tr [argument] -"what" ["with"]` | Replaces or deletes specific substrings within the input |
| `touch` | `touch filename` | Generates a new empty file |
| `batch` | `batch filename` | Executes a sequence of commands from a script file |

## Architecture
The system is built on strict **Object-Oriented Programming (OOP)** principles, prioritizing modularity and extensibility. By using a polymorphic command structure, the shell is designed for easy scaling; adding a new command simply requires implementing a new class without modifying the core execution engine.

Every command follows a structured **three-stage** execution pipeline:
* **Lexical Analysis (`Core/Lexer`):** The input string is **tokenized**, identifying arguments and special operators like `|`, `>`, `<`, and `>>`.

* **Parsing & Object Creation (`Core/Parser`):** The parser validates the token stream against the interpreter's grammar. Once a command is verified as valid, the Parser instantiates a specific **Command Object** (e.g., `EchoCommand`, `WcCommand`) populated with the necessary arguments and redirection metadata.

* **Execution (`Core/Interpreter`):** The interpreter triggers the `execute(istream& input, ostream& output)` method defined within the command object. Each class encapsulates its own execution logic, managing its own system calls and I/O stream handling independently.

## Examples

### Basic Commands:
```
# Print text to the terminal
$ echo "Hello World!"
Hello World!

# Count words in a string
$ wc -w "Hello my name is ..."
5

# Change prompt
$ prompt "?"
[Outputs ? as prompt]

# Read and display content from a file
$ echo <input.txt
[Content of input.txt]

# Redirect input from one file into another
$ echo input.txt >output.txt
# output.txt now contains the contents of input.txt
```

### Pipelines:
```
# Send a string to the word counter to get a character count
$ echo "Testing my interpreter" | wc -c
22

# Output the first 5 lines of a file and replace "error" with "FIXED"
$ head -n5 log.txt | tr "error" -"FIXED"
[Outputs replaced text]

# Take a string, count its words, and save that count to a file
$ echo "Modern C++ is powerful" | wc -w > word_count.txt
```

### File Management:
```
# Create a new configuration file
$ touch config.cfg

# Quickly clear the contents of a log file without deleting it
$ truncate system.log

# Remove a temporary file
$ rm old_data.tmp
```

### Batch Command:
```
# Execute a script containing a list of commands
$ batch setup_env.txt

# Inside setup_env.txt, you might have:
# touch logs.txt
# echo "Environment initialized."
# batch commands.txt
...
```
## License
Distributed under the [MIT](License) License.
