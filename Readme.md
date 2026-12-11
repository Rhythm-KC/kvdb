# A simple key value database. 
This is a simple project to learn more about key value store databases that are in memory and fast.

# The objective
The objective here is to learn about key value datastores and the following.
- How can they be crash resistance. So no data loss in case of crash.
- How are they optimized for speed. Reading and writing and loading of data is fast.

# Plan
## Phase 1
A cmdline interactive simple application with write, view and create functionality
- The write cmd will write a key value pair to a table.
- The create cmd will create a "table" with name.
- The view cmd will show the key value data store in a table.
The application should launch when the user runs the program.
The data will not be persisted between runs in this phase.
In case of any interrupt or kill signal. The program must close gracefully.

### Write 
 The write cmd will work as follows.
Write tablename key value [-o]
- If the table does not exist an appropriate msg need to be shown to the user.
- If the key exists do not override if -o flag is not present and inform that.
### Create
The create cmd will work as follows.
Create tablename
- If the table already exists.View the contents of the table.
- Let the user know the new table has been created.
### View 
The view cmd will work as follows.
View tablename [-count]
- If the table does not exists. Promp the user with an appropriate msg.
- If the does exists than show the first 50 contents. 
    - If count argument is present than show at most n values
### Exit.
This cmd will exit the program.
