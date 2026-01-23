// Onomata Tzanatos Dionyses        Kwnstantinos Velissaris
// AM      2022202400203            2022202400021
// Mail    dit24203@go.uop.gr       dit24021@go.uop.gr

#include "dd_library.h"

int main(void){
	printf("Simple Hash Dictionary (modular)\n");
	FILE *fp = fopen("dictionary.txt", "r");
	if(!fp){
		fprintf(stderr, "Failed to open dictionary.txt in current folder.\n");
		return 1;
	}

	int mode = 0;
	printf("Select mode: 1=basic hash, 2=anagram dictionary: ");
	if(scanf("%d", &mode) != 1) mode = 1;
	getchar();

	unsigned int max_words = 0;
	printf("Enter number of words to load (0 for full file): ");
	if(scanf("%u", &max_words) != 1) max_words = 0;
	getchar();

	char buffer[4096];
	unsigned int loaded = 0;

	if(mode == 1){
		ht_init();
		while((max_words==0 || loaded < max_words) && fgets(buffer, sizeof(buffer), fp)){
			size_t len = strlen(buffer);
			while(len>0 && (buffer[len-1]=='\n' || buffer[len-1]=='\r' || isspace((unsigned char)buffer[len-1]))) { buffer[--len]='\0'; }
			if(len==0) continue;
			char *s = safe_strdup(buffer);
			if(!s){ fprintf(stderr, "Out of memory while duplicating string\n"); break; }
			int pos = ht_insert_takeownership(s);
			if(pos < 0){
				free(s);
				fprintf(stderr, "Hash table full, stopped loading.\n");
				break;
			}
			loaded++;
		}
		fclose(fp);
		printf("Loaded %u words into hash table.\n", loaded);
	} else {
		anag_init();
		while((max_words==0 || loaded < max_words) && fgets(buffer, sizeof(buffer), fp)){
			size_t len = strlen(buffer);
			while(len>0 && (buffer[len-1]=='\n' || buffer[len-1]=='\r' || isspace((unsigned char)buffer[len-1]))) { buffer[--len]='\0'; }
			if(len==0) continue;
			char *s = safe_strdup(buffer);
			if(!s){ fprintf(stderr, "Out of memory while duplicating string\n"); break; }
			int pos = anag_insert_takeownership(s);
			if(pos < 0){
				free(s);
				fprintf(stderr, "Anagram table full, stopped loading.\n");
				break;
			}
			loaded++;
		}
		fclose(fp);
		printf("Loaded %u words into anagram table.\n", loaded);
	}

	// interactive search
	while(1){
		printf("\nEnter word to search (or .exit to quit): ");
		if(!fgets(buffer, sizeof(buffer), stdin)) break;
		size_t len = strlen(buffer);
		while(len>0 && (buffer[len-1]=='\n' || buffer[len-1]=='\r')) { buffer[--len]='\0'; }
		if(len==0) continue;
		if(strcmp(buffer, ".exit") == 0) break;
		if(strcmp(buffer, ".stats") == 0){
			if(mode==1) ht_print_stats();
			else printf(".stats not available for anagram mode\n");
			continue;
		}
		if(strcmp(buffer, ".anstats") == 0){
			if(mode==2) anag_print_stats();
			else printf(".anstats only valid in anagram mode\n");
			continue;
		}
		unsigned int hidx=0, pos=0;
		if(mode==1){
			int found = ht_search(buffer, &hidx, &pos);
			if(found){
				printf("Found '%s' -> hash=%u, table_index=%u\n", buffer, hidx, pos);
			} else {
				printf("'%s' NOT FOUND in dictionary. (hash would be %u)\n", buffer, strtohash(buffer));
			}
		} else {
			int found = anag_search(buffer, &hidx, &pos);
			if(found){
				printf("Anagrams found -> hash=%u, table_index=%u\n", hidx, pos);
				anag_print_chain_at(pos);
			} else {
				unsigned int hh = anag_sorted_hash(buffer);
				printf("No anagrams found for '%s' (hash would be %u)\n", buffer, hh);
			}
		}
	}

	ht_free();
	printf("Exiting. Memory freed.\n");
	return 0;
}

