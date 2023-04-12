/*Checks if lowest value but is 1*/
int exist(size_t pa);

/*Shifts lth offset*/
size_t shift(size_t t_shift, int l);

/*Tests run to ensure code quality*/
void test();

/*Creates new page*/
size_t create_page(size_t pa);

/*Creates size_t number to help bit shift specfic part of virtual address*/
size_t create_and(int n);

/*Adds valid bit at end of new page table entry*/
size_t validate(size_t t);

/*Removes physical offset*/
size_t isolate_off(size_t t);

