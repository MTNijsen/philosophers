/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   philo_logic.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.codam.nl>           +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/03/02 15:24:57 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/04/02 13:25:34 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	left_grab(t_philo *data)
{
	pthread_mutex_lock(data->left_fork);
	if (print_philo(data, FORK))
		return (unlock_mutexes(data->left_fork, NULL), 1);
	pthread_mutex_lock(data->right_fork);
	if (print_philo(data, FORK))
		return (unlock_mutexes(data->left_fork, data->right_fork), 1);
	return (0);
}

int	right_grab(t_philo *data)
{
	pthread_mutex_lock(data->right_fork);
	if (print_philo(data, FORK))
		return (unlock_mutexes(data->right_fork, NULL), 1);
	pthread_mutex_lock(data->left_fork);
	if (print_philo(data, FORK))
		return (unlock_mutexes(data->left_fork, data->right_fork), 1);
	return (0);
}

int	eat(t_philo *data)
{
	pthread_mutex_lock(data->m_access);
	data->last_eaten = ft_gettime(data->time->time_at_start);
	pthread_mutex_unlock(data->m_access);
	if (print_philo(data, EAT))
		return (unlock_mutexes(data->left_fork, data->right_fork), 1);
	ft_usleep(data->time->time_to_eat, data);
	if (data->time->times_to_eat != 0)
	{
		++data->times_eaten;
		pthread_mutex_lock(data->time->print_access);
		if (data->times_eaten == data->time->times_to_eat)
			++data->time->finished_eating;
		pthread_mutex_unlock(data->time->print_access);
	}
	pthread_mutex_unlock(data->left_fork);
	pthread_mutex_unlock(data->right_fork);
	return (0);
}

int	psleep(t_philo *data)
{
	int	thinkingtime;

	if (print_philo(data, SLEEP))
		return (1);
	ft_usleep(data->time->time_to_sleep, data);
	if (print_philo(data, THINK))
		return (1);
	thinkingtime = ft_gettime(data->time->time_at_start) - data->last_eaten - \
	data->time->time_to_eat - data->time->time_to_sleep;
	if (thinkingtime > 0)
		ft_usleep(thinkingtime, data);
	return (0);
}

void	*thread_logic(void *args)
{
	t_philo	*data;

	data = (t_philo *)args;
	pthread_mutex_lock(data->time->print_access);
	pthread_mutex_unlock(data->time->print_access);
	ft_usleep(data->index % 2 * 10, data);
	if (data->left_fork == data->right_fork)
		return (NULL);
	while (1)
	{
		if (data->index % 2)
		{
			if (right_grab(data))
				break ;
		}
		else
			if (left_grab(data))
				break ;
		if (eat(data))
			break ;
		if (psleep(data))
			break ;
	}
	return (NULL);
}
