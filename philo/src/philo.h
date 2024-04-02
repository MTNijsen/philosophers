/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   philo.h                                            :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.codam.nl>           +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/16 18:17:47 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/04/02 13:31:03 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>

typedef struct time
{
	pthread_mutex_t	*print_access;
	unsigned int	time_to_die;
	unsigned int	time_to_eat;
	unsigned int	time_to_sleep;
	unsigned int	finished_eating;
	unsigned int	times_to_eat;
	unsigned int	philo_total;
	int				kill;
	struct timeval	time_at_start;
}	t_time;

typedef struct philo
{
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	*m_access;
	unsigned long	last_eaten;
	unsigned int	times_eaten;
	t_time			*time;
	unsigned int	index;
}	t_philo;

typedef struct philolist
{
	t_philo				*philo;
	pthread_t			thread;
}	t_philolist;

int				parse_args(int argc, char *argv[], t_time *times);
int				init_philos(t_philolist **philos, t_time *times);
int				init_mutex(t_philolist *philos);
int				start_threads(t_philolist *philos);
void			*thread_logic(void *args);
void			monitor(t_philolist *philos);

void			print_death(t_philo *philo);
int				print_philo(t_philo *philo, char *cmd);
unsigned long	ft_gettime(struct timeval time_at_start);
void			ft_usleep(unsigned long time, t_philo *philo);
int				ft_strtoui(char *nptr, unsigned int *input);

void			kill_threads(t_philolist *philos);
void			free_philos(t_philolist *philos);
void			unlock_mutexes(pthread_mutex_t *mutex1, \
pthread_mutex_t *mutex2);
void			destroy_mutexes(pthread_mutex_t *mutexes, t_philolist *philos, \
unsigned int mutex_count);

#define FORK "has taken a fork\n"
#define EAT "is eating\n"
#define SLEEP "is sleeping\n"
#define THINK "is thinking\n"
#define ALIVE "ITS A ALIVE\n"
