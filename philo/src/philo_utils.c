/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   philo_utils.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.codam.nl>           +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/03/02 15:27:11 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/03/28 16:37:55 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

unsigned long	ft_gettime(struct timeval time_at_start)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec - time_at_start.tv_sec) * 1000 + \
	(tv.tv_usec - time_at_start.tv_usec) * 0.001);
}

int	print_philo(t_philo *philo, char *cmd)
{
	pthread_mutex_lock(philo->time->print_access);
	if (philo->time->kill)
		return (unlock_mutexes(philo->time->print_access, NULL), 1);
	printf("%lu %u %s", \
		ft_gettime(philo->time->time_at_start), philo->index, cmd);
	pthread_mutex_unlock(philo->time->print_access);
	return (0);
}

void	print_death(t_philo *philo)
{
	pthread_mutex_lock(philo->time->print_access);
	printf("%lu %d died\n", \
		ft_gettime(philo->time->time_at_start), philo->index);
	philo->time->kill = 1;
	pthread_mutex_unlock(philo->time->print_access);
}

void	ft_usleep(unsigned long time, t_philo *philo)
{
	unsigned long	start;

	start = ft_gettime(philo->time->time_at_start);
	while (ft_gettime(philo->time->time_at_start) < start + time)
	{
		usleep(100);
		pthread_mutex_lock(philo->time->print_access);
		if (philo->time->kill == 1)
		{
			pthread_mutex_unlock(philo->time->print_access);
			break ;
		}
		pthread_mutex_unlock(philo->time->print_access);
	}
}
