#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 5000
#define TIME_LINE_LENGTH 29


FILE *file;

typedef struct{
	int hours, mins, secs, msecs;
} time_descriptor_t;

typedef struct{
	time_descriptor_t from, to;
} time_interval_t;


long get_next_time_line(char *buf);
time_interval_t breakdown_time_line(char *time_line);
void do_the_time_shift(time_interval_t *time_interval, int time_shift_msecs);

/**
 *
 */
int main(int argc, char const *argv[])
{
	char const *filename = argv[1];
	int const time_shift_msecs = atoi(argv[2]);

	file = fopen(filename, "r+");

	if(file == NULL){
		fprintf(stderr, "Error while opening the file.\n");
		return 1;
	}

	long curr_line_loc;
	char time_line[MAX_LINE_LENGTH]; // use MAX_LINE_LENGTH because get_next_time_line() uses this variable

	time_interval_t time_interval;

	while(1){
		curr_line_loc = get_next_time_line(time_line);

		if(curr_line_loc == -1){
			break;
		}

		time_interval = breakdown_time_line(time_line);
		do_the_time_shift(&time_interval, time_shift_msecs);
		sprintf(time_line, "%02d:%02d:%02d,%03d --> %02d:%02d:%02d,%03d", time_interval.from.hours, time_interval.from.mins, time_interval.from.secs, time_interval.from.msecs,
																time_interval.to.hours, time_interval.to.mins, time_interval.to.secs, time_interval.to.msecs);

		fputs(time_line, file);
	}

	fclose(file);

	return 0;
}


long get_next_time_line(char *buf){
	int index;
	int c;
	long curr_line_loc;
	int r_flag;

	while(1){
		index = 0;
		curr_line_loc = ftell(file);

		while((c = fgetc(file)) != '\n'){
			if(c == EOF){
				return -1;
			}

			buf[index++] = (char)c;
		}

		// check for \r
		if(buf[index-1] == '\r'){
			buf[--index] = '\0';
			r_flag = 1;
		}else{
			r_flag = 0;
		}
		
		if(index == TIME_LINE_LENGTH){
			if(buf[13] == '-' && buf[14] == '-' && buf[15] == '>'){ // weak checking
				fseek(file, -(TIME_LINE_LENGTH + 1 + r_flag), SEEK_CUR); // go to the beginning of the line (+1 because '\n' has been also read)
				return curr_line_loc;
			}
		}
	}
}


time_interval_t breakdown_time_line(char *time_line){
	time_line[2] = time_line[5] = time_line[8] = time_line[12] = time_line[19] = time_line[22] = time_line[25] = time_line[29] = '\0';

	time_interval_t time_interval = { {atoi(&time_line[0]) , atoi(&time_line[3]) , atoi(&time_line[6]) , atoi(&time_line[9])} , 
										{atoi(&time_line[17]) , atoi(&time_line[20]) , atoi(&time_line[23]) , atoi(&time_line[26])} };

	return time_interval;
}


void do_the_time_shift(time_interval_t *time_interval, int time_shift_msecs){
	
	long from_in_msecs = time_interval->from.msecs + 1000*time_interval->from.secs + 60*1000*time_interval->from.mins + 60*60*1000*time_interval->from.hours;
	long to_in_msecs = time_interval->to.msecs + 1000*time_interval->to.secs + 60*1000*time_interval->to.mins + 60*60*1000*time_interval->to.hours;

	from_in_msecs += time_shift_msecs;
	to_in_msecs += time_shift_msecs;

	time_interval->from.msecs = (int)from_in_msecs%1000;
	time_interval->from.secs = (int)from_in_msecs/1000%60;
	time_interval->from.mins = (int)from_in_msecs/1000/60%60;
	time_interval->from.hours = (int)from_in_msecs/1000/60/60;

	time_interval->to.msecs = (int)to_in_msecs%1000;
	time_interval->to.secs = (int)to_in_msecs/1000%60;
	time_interval->to.mins = (int)to_in_msecs/1000/60%60;
	time_interval->to.hours = (int)to_in_msecs/1000/60/60;
}
