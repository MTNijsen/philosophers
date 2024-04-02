/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   monitor.c                                          :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.codam.nl>           +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/03/27 16:08:36 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/04/02 13:31:49 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	monitor(t_philolist *philos)
{
	unsigned int	i;
	t_philo			*philo;

	i = 0;
	while (i < philos->philo->time->philo_total)
	{
		philo = philos[i].philo;
		pthread_mutex_lock(philo->m_access);
		if (ft_gettime(philo->time->time_at_start)
			> philo->last_eaten + philo->time->time_to_die)
		{
			print_death(philo);
			pthread_mutex_unlock(philo->m_access);
			break ;
		}
		pthread_mutex_lock(philo->time->print_access);
		if (philo->time->finished_eating == philos->philo->time->philo_total)
		{
			philo->time->kill = 1;
			unlock_mutexes(philo->time->print_access, philo->m_access);
			break ;
		}
		unlock_mutexes(philo->time->print_access, philo->m_access);
		i = (i + 1) % philos->philo->time->philo_total;
	}
}
