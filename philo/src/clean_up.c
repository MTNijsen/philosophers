/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   clean_up.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.codam.nl>           +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/03/02 15:25:51 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/04/02 13:33:39 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	kill_threads(t_philolist *philos)
{
	unsigned int	i;

	i = -1;
	while (++i < philos->philo->time->philo_total && philos[i].thread)
		pthread_join(philos[i].thread, NULL);
}

void	free_philos(t_philolist *philos)
{
	unsigned int	i;

	i = -1;
	if (philos[0].philo->time->print_access)
	{
		pthread_mutex_destroy(philos[0].philo->time->print_access);
		free(philos->philo->time->print_access);
	}
	if (philos[0].philo->left_fork)
	{
		while (++i < philos->philo->time->philo_total)
		{
			pthread_mutex_destroy(philos[i].philo->left_fork);
			pthread_mutex_destroy(philos[i].philo->m_access);
		}
		free(philos[0].philo->left_fork);
	}
	if (philos[0].philo)
		free(philos[0].philo);
	if (philos)
		free(philos);
}

void	destroy_mutexes(pthread_mutex_t *mutexes, t_philolist *philos, \
unsigned int mutex_count)
{
	unsigned int	i;

	i = -1;
	while (++i < mutex_count)
		pthread_mutex_destroy(&mutexes[i]);
	free(mutexes);
	philos->philo->left_fork = NULL;
}

void	unlock_mutexes(pthread_mutex_t *mutex1, pthread_mutex_t *mutex2)
{
	if (mutex1)
		pthread_mutex_unlock(mutex1);
	if (mutex2)
		pthread_mutex_unlock(mutex2);
}
