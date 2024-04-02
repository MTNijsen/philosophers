/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   philo_init.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.codam.nl>           +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/03/02 15:27:57 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/04/02 13:36:39 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	parse_args(int argc, char *argv[], t_time *times)
{
	if (argc == 6 && (ft_strtoui(argv[5], (unsigned int *)&times->times_to_eat) \
	|| !times->times_to_eat))
		return (1);
	if (argc == 5)
		times->times_to_eat = 0;
	if (!(argc == 5 || argc == 6) || \
		ft_strtoui(argv[1], &times->philo_total) || \
		ft_strtoui(argv[2], &times->time_to_die) || \
		ft_strtoui(argv[3], &times->time_to_eat) || \
		ft_strtoui(argv[4], &times->time_to_sleep))
		return (1);
	times->kill = 0;
	times->finished_eating = 0;
	if (!&times->philo_total)
		return (1);
	return (0);
}

static pthread_mutex_t	*init_access(void)
{
	pthread_mutex_t	*access;

	access = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
	if (!access)
		return (NULL);
	memset(access, 0, sizeof(pthread_mutex_t));
	if (pthread_mutex_init(access, NULL) == -1)
		return (free(access), NULL);
	return (access);
}

void	*thread_logic(void *args);

int	init_philos(t_philolist **philos, t_time *times)
{
	t_philo			*philo;
	unsigned int	i;

	*philos = (t_philolist *)malloc(sizeof(t_philolist) * times->philo_total);
	if (!*philos)
		return (1);
	philo = (t_philo *)malloc(sizeof(t_philo) * times->philo_total);
	if (!philo)
		return (free(*philos), 1);
	i = -1;
	times->print_access = init_access();
	if (!times->print_access)
		return (free(*philos), free(philo), 1);
	while (++i < times->philo_total)
	{
		(*philos)[i].philo = &philo[i];
		memset((*philos)[i].philo, 0, sizeof(t_philo));
		(*philos)[i].philo->time = times;
		(*philos)[i].philo->index = i +1;
		(*philos)[i].thread = 0;
	}
	return (0);
}

int	init_mutex(t_philolist *philos)
{
	pthread_mutex_t		*mutexes;
	unsigned int		i;

	mutexes = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) \
		* 2 * philos->philo->time->philo_total);
	if (!mutexes)
		return (1);
	memset(mutexes, 0, sizeof(pthread_mutex_t) * 2 * \
		philos->philo->time->philo_total);
	i = -1;
	while (++i < 2 * philos->philo->time->philo_total)
	{
		if (pthread_mutex_init(&mutexes[i], NULL) == -1)
			return (destroy_mutexes(mutexes, philos, i), 1);
	}
	i = -1;
	while (++i < philos->philo->time->philo_total)
	{
		philos[i].philo->left_fork = &mutexes[i * 2];
		philos[i].philo->right_fork = &mutexes[((i + 1) * 2) % \
			(2 * philos->philo->time->philo_total)];
		philos[i].philo->m_access = &mutexes[(i * 2 + 1)];
	}
	return (0);
}

int	start_threads(t_philolist *philos)
{
	unsigned int	i;

	i = 0;
	pthread_mutex_lock(philos[0].philo->time->print_access);
	while (i < philos->philo->time->philo_total)
	{
		if (pthread_create(&philos[i].thread, NULL, \
		thread_logic, philos[i].philo) == -1)
		{
			philos->philo->time->kill = 1;
			pthread_mutex_unlock(philos->philo->time->print_access);
			return (1);
		}
		++i;
	}
	gettimeofday(&philos[0].philo->time->time_at_start, NULL);
	pthread_mutex_unlock(philos[0].philo->time->print_access);
	return (0);
}
