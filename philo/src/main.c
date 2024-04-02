/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: mnijsen <mnijsen@student.codam.nl>           +#+                     */
/*                                                   +#+                      */
/*   Created: 2024/02/27 17:10:54 by mnijsen       #+#    #+#                 */
/*   Updated: 2024/04/02 13:31:26 by mnijsen       ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char *argv[])
{
	t_time			times;
	t_philolist		*philos;

	if (parse_args(argc, argv, &times))
		return (1);
	if (init_philos(&philos, &times))
		return (1);
	if (init_mutex(philos))
		return (free_philos(philos), 1);
	if (!start_threads(philos))
		monitor(philos);
	kill_threads(philos);
	free_philos(philos);
	return (0);
}
// heb abarteld crush my dreams when i think its done
//f0r2s9% ./a.out 4 410 200 100 should run forever